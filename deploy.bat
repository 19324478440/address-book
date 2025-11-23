@echo off
REM 一键部署脚本 (Windows)

echo =========================================
echo 通讯录管理系统 - 一键部署脚本
echo =========================================
echo.

REM 检查Docker是否安装
docker --version >nul 2>&1
if %errorlevel% neq 0 (
    echo 错误: 未安装Docker Desktop，请先安装
    echo 下载地址: https://www.docker.com/products/docker-desktop
    pause
    exit /b 1
)

docker-compose --version >nul 2>&1
if %errorlevel% neq 0 (
    echo 错误: 未安装docker-compose
    pause
    exit /b 1
)

echo.
echo 步骤 1/3: 停止旧容器（如果存在）...
docker-compose down

echo.
echo 步骤 2/3: 构建并启动服务...
docker-compose up -d --build

echo.
echo 步骤 3/3: 等待服务启动...
timeout /t 5 /nobreak >nul

echo.
echo =========================================
echo 部署完成！
echo =========================================
echo.
echo 服务器地址: http://localhost:8080
echo.
echo 查看日志: docker-compose logs -f
echo 停止服务: docker-compose down
echo 重启服务: docker-compose restart
echo.

pause

