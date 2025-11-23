@echo off
REM 通讯录服务器启动脚本 (Windows)

echo 正在启动通讯录服务器...

REM 检查MySQL服务
sc query MySQL >nul 2>&1
if %errorlevel% neq 0 (
    echo 警告: MySQL服务可能未运行，请确保MySQL已启动
)

REM 初始化数据库（如果需要）
if not exist "database_initialized.flag" (
    echo 正在初始化数据库...
    mysql -u root -p < init_database.sql
    if %errorlevel% equ 0 (
        echo. > database_initialized.flag
    )
)

REM 启动服务器
server.exe

REM 如果编译后的可执行文件在其他位置，修改上面的路径
REM build\Release\server.exe

pause

