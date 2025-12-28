CREATE USER IF NOT EXISTS 'mysqluser'@'%' IDENTIFIED WITH mysql_native_password BY 'mysqlpassword';
GRANT ALL PRIVILEGES ON mysqldb.* TO 'mysqluser'@'%';
SET GLOBAL max_connections = 10;
FLUSH PRIVILEGES;