#!/bin/bash

# 通讯录服务器启动脚本

echo "正在启动通讯录服务器..."

# 检查MySQL服务是否运行
if ! pgrep -x "mysqld" > /dev/null; then
    echo "警告: MySQL服务可能未运行，请确保MySQL已启动"
fi

# 检查数据库是否存在
mysql -u root -p -e "USE addressbook;" 2>/dev/null
if [ $? -ne 0 ]; then
    echo "正在初始化数据库..."
    mysql -u root -p < init_database.sql
fi

# 启动服务器
./server

# 如果编译后的可执行文件在其他位置，取消下面的注释
# ./build/server

