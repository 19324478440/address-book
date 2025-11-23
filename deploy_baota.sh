#!/bin/bash

# 宝塔面板一键部署脚本
# 在宝塔面板的终端中运行此脚本

echo "========================================="
echo "宝塔面板一键部署脚本"
echo "========================================="

# 检查Docker是否安装
if ! command -v docker &> /dev/null; then
    echo "正在安装Docker..."
    if [ -f /etc/redhat-release ]; then
        yum install -y docker
    else
        apt-get update
        apt-get install -y docker.io
    fi
    systemctl start docker
    systemctl enable docker
fi

# 检查docker-compose是否安装
if ! command -v docker-compose &> /dev/null; then
    echo "正在安装docker-compose..."
    # Ubuntu 22.04+ 直接下载二进制文件（避免pip的externally-managed-environment错误）
    curl -L "https://github.com/docker/compose/releases/download/v2.24.0/docker-compose-$(uname -s)-$(uname -m)" -o /usr/local/bin/docker-compose
    chmod +x /usr/local/bin/docker-compose
    # 验证安装
    docker-compose --version || {
        echo "docker-compose安装失败，尝试使用apt安装..."
        apt-get update
        apt-get install -y docker-compose
    }
fi

# 检查当前目录
if [ ! -f "docker-compose.yml" ]; then
    echo "错误: 请在项目根目录运行此脚本"
    exit 1
fi

# 部署
echo "正在启动服务..."
docker-compose down
docker-compose up -d --build

echo ""
echo "========================================="
echo "部署完成！"
echo "========================================="
echo ""
echo "服务地址: http://$(curl -s ifconfig.me):8080"
echo ""
echo "查看状态: docker-compose ps"
echo "查看日志: docker-compose logs -f"
echo "停止服务: docker-compose down"
echo ""

