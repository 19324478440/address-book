cmake_minimum_required(VERSION 3.10)
project(AddressBookServer)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 查找MySQL Connector/C++
find_path(MYSQLCPPCONN_INCLUDE_DIR 
    mysql_connection.h
    PATHS
    /usr/include/cppconn
    /usr/local/include/cppconn
    /opt/mysql-connector-c++/include
    C:/mysql-connector-c++/include
)

find_library(MYSQLCPPCONN_LIBRARY
    NAMES mysqlcppconn
    PATHS
    /usr/lib
    /usr/local/lib
    /opt/mysql-connector-c++/lib
    C:/mysql-connector-c++/lib
)

# 查找MySQL客户端库
find_library(MYSQLCLIENT_LIBRARY
    NAMES mysqlclient libmysqlclient
    PATHS
    /usr/lib
    /usr/local/lib
    /usr/lib/x86_64-linux-gnu
    /usr/lib64/mysql
    C:/mysql/lib
)

# 包含目录
include_directories(
    ${MYSQLCPPCONN_INCLUDE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}
)

# 源文件
set(SOURCES
    server.cpp
)

# 可执行文件
add_executable(${PROJECT_NAME} ${SOURCES})

# 链接库
target_link_libraries(${PROJECT_NAME}
    ${MYSQLCPPCONN_LIBRARY}
    ${MYSQLCLIENT_LIBRARY}
    pthread
)

# 如果是Windows，可能需要额外的库
if(WIN32)
    target_link_libraries(${PROJECT_NAME} ws2_32)
endif()

