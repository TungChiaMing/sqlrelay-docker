.PHONY: clean debug sqlrelay_conn

CXX = g++
CXXFLAGS = --std=c++17 -g -flto -O3 -march=native -Wall -Wextra -Wpedantic -Wdisabled-optimization -Wredundant-decls -Wshadow

ICONV_PATH = ./IconvConverter
ICONV_INC_PATH_FLAGS = -I$(ICONV_PATH)

# --- SQL Relay / extra flags (ADDED) ---
SQLRELAY_INC = -I/usr/local/include # g++ -I/usr/local/include -c sqlrclient.cpp
SQLRELAY_LIBS = -L/usr/local/lib -lsqlrclient -lrudiments # g++ -o sqlrclient sqlrclient.o -L/usr/local/lib -lsqlrclient -lrudiments
# ---------------------------------------

ICONV_SRC = $(wildcard $(ICONV_PATH)/*.cpp)
SQLRELAYCONN_SRC = sqlrelayconn.cpp

# Convert .cpp source files to .o object files
ICONV_OBJ = $(ICONV_SRC:.cpp=.o)
SQLRELAYCONN_OBJ = $(SQLRELAYCONN_SRC:.cpp=.o)

OBJ = $(SQLRELAYCONN_OBJ) $(ICONV_OBJ)

# Default build target
sqlrelayconn: $(OBJ)
	$(CXX) $(CPPFLAGS) -o $@ $(OBJ) $(SQLRELAY_LIBS)


# Object files depend on these flags
# Keep the original pattern but append SQLRELAY_INC
$(OBJ): CPPFLAGS = $(ICONV_INC_PATH_FLAGS) $(SQLRELAY_INC) $(CXXFLAGS)

# Clean target
clean:
	rm -f ./*.o $(ICONV_PATH)/*.o sqlrelayconn
