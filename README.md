sqlrsh -host 127.0.0.1 -port 9000 -user relayuser -password relaypassword

mysql -h 127.0.0.1 -P 3306 -u root -pPassw0rd
SELECT user, host, plugin FROM mysql.user;

su -s /bin/bash nobody -c "sqlr-status -id example"

SELECT DATABASE(), SUBSTRING_INDEX(USER(),'@',-1) AS client_host;