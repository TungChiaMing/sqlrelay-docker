#include <sqlrelay/sqlrclient.h>
#include <iostream>
#include <vector>
#include <thread>
#include <sstream>
#include <mutex>
#include <map>
#include <csignal>
#include <unordered_map>
#include <cstring>
#include <arpa/inet.h>
#include <netdb.h>

#include "IconvConverter/IconvConverter.hpp"

struct ThreadLog {
    int id;
    std::time_t start_time;
    std::time_t end_time;
};

std::vector<ThreadLog> logs;
std::mutex log_mutex;

volatile std::sig_atomic_t stopFlag = 0;

void handle_sigint(int /*signal*/) {
    stopFlag = 1;
}

void test_host_randomization() {
	
	sqlrconnection *con=new sqlrconnection("10.100.200.11,10.100.200.12", 9000, "", "relayuser", "relaypassword", 0, 1);

	sqlrcursor *cur=new sqlrcursor(con);

	cur->sendQuery("select 1"); // 		pvt->_ics.setHost(pvt->_server);

	con->endSession();

	cur->sendQuery("SELECT SYSDATE()");

	con->endSession();

	delete cur;
	delete con;
}

void test_db_failover() {
	sqlrconnection *con=new sqlrconnection("10.100.200.11,10.100.200.12", 9000, "", "relayuser", "relaypassword", 0, 1);
	sqlrcursor *cur=new sqlrcursor(con);

	std::unordered_map<std::string, int> dbCount;
	int iteration = 0;
	while (!stopFlag && iteration < 100) {
		try {
			cur->sendQuery("SELECT @@hostname, DATABASE() AS db_name, SUBSTRING_INDEX(USER(),'@',-1) AS client_host;");

			uint64_t rows = cur->rowCount();

				for (uint64_t r = 0; r < rows; ++r) {
					std::string dbHost = cur->getField(r, static_cast<uint32_t>(0));
					std::string dbName = cur->getField(r, static_cast<uint32_t>(1));
					std::string clientHost = cur->getField(r, static_cast<uint32_t>(2));

					char dbIP[INET_ADDRSTRLEN] = {0};
					struct hostent *he = ::gethostbyname(dbHost.c_str());
					if (he && he->h_addr_list[0]) {
						inet_ntop(AF_INET, he->h_addr_list[0], dbIP, sizeof(dbIP));
					} else {
						strncpy(dbIP, "unknown", sizeof(dbIP) - 1);
					}

					std::string key = std::string(clientHost) + " | " + std::string(dbIP);
					dbCount[key]++;

					std::cout << "SQL Relay: " << clientHost
										<< " | DB: " << dbIP
										<< std::endl;
				}

			con->endSession();
		} catch (const std::exception &e) {
			std::cerr << "Error querying SQL Relay: " << e.what() << std::endl;
		}

		iteration++;
		std::this_thread::sleep_for(std::chrono::seconds(1));
	}

	std::cout << "\n===== DB Connection Count =====\n";
	for (const auto &pair : dbCount) {
		std::cout << pair.first << " : " << pair.second << " times" << std::endl;
	}

	delete cur;
	delete con;
}

void test_queueing_helper(int id) {
	try {
		sqlrconnection *con = new sqlrconnection(
				"10.100.200.11,10.100.200.12", 9000, "", "relayuser", "relaypassword", 0, 1
		);
		sqlrcursor *cur = new sqlrcursor(con);

		auto start = std::chrono::system_clock::now();
		std::time_t t_start = std::chrono::system_clock::to_time_t(start);

		cur->sendQuery("SELECT SLEEP(2)");

		auto end = std::chrono::system_clock::now();
		std::time_t t_end = std::chrono::system_clock::to_time_t(end);


		{
			std::lock_guard<std::mutex> guard(log_mutex);
			logs.push_back({id, t_start, t_end});
		}


		delete cur;
		con->endSession();
		delete con;
	} catch (std::exception &e) {
		std::cerr << "Thread " << id << " exception: " << e.what() << std::endl;
	}
}

void test_queueing() {
	const int total_connections = 20;
	std::vector<std::thread> threads;

	for (int i = 0; i < total_connections; ++i) {
		threads.emplace_back(test_queueing_helper, i);
	}

	for (auto &t : threads) t.join();

	std::map<std::pair<std::time_t, std::time_t>, std::vector<int>> grouped;
	for (const auto &log : logs) {
		grouped[{log.start_time, log.end_time}].push_back(log.id);
	}

	std::cout << "\n==================== THREAD LOGS ====================\n";
	std::cout << "IDs\tStart Time\t\tEnd Time\n";
	for (const auto &entry : grouped) {
		const auto &ids = entry.second;
		const auto &times = entry.first;
		for (size_t i = 0; i < ids.size(); ++i) {
			if (i == 0) {
				std::cout << ids[i] << "\t" 
									<< std::ctime(&times.first) 
									<< "\t" << std::ctime(&times.second);
			} else {
				std::cout << ids[i] << "\n";
			}
		}
		std::cout << "----------------------------------------------------\n";
	}
	std::cout << "====================================================\n";

}



void iconverter() {
	const std::vector<unsigned char> big5_bytes = {
		0xB3, 0x5C,  // 許
		0xA5, 0x5C,  // 功
		0xBB, 0x5C,  // 蓋
		0xA2, 0x5F  // 栢
	};

	std::cout << "[Big5 raw bytes]\n";
	for (unsigned char b : big5_bytes) {
		printf("%02X ", b);
	}
	std::cout << "\n";
	
	std::string big5_data(
			reinterpret_cast<const char*>(big5_bytes.data()),
			big5_bytes.size()
	);

	try {
			IconvConverter converter("UTF-8", "BIG5");

			std::string utf8 =
					converter.convert(std::string_view(big5_data));

			std::cout << "[iconverter test]\n";
			std::cout << "Big5 bytes -> UTF-8 string:\n";
			std::cout << utf8 << std::endl;

	} catch (const std::exception& e) {
			std::cerr << "iconverter failed: " << e.what() << std::endl;
	}
}


int main() {
	iconverter();

	// test_db_failover();
	return 0;
}