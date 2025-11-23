#!/bin/bash

# 一键部署脚本

echo "========================================="
echo "通讯录管理系统 - 一键部署脚本"
echo "========================================="

# 检查Docker是否安装
if ! command -v docker &> /dev/null; then
    echo "错误: 未安装Docker，请先安装Docker"
    echo "安装命令: curl -fsSL https://get.docker.com | sh"
    exit 1
fi

if ! command -v docker-compose &> /dev/null; then
    echo "错误: 未安装docker-compose，请先安装docker-compose"
    exit 1
fi

echo ""
echo "步骤 1/3: 停止旧容器（如果存在）..."
docker-compose down

echo ""
echo "步骤 2/3: 构建并启动服务..."
docker-compose up -d --build

echo ""
echo "步骤 3/3: 等待服务启动..."
sleep 5

# 检查服务状态
echo ""
echo "========================================="
echo "部署完成！"
echo "========================================="
echo ""
echo "服务状态:"
docker-compose ps

echo ""
echo "服务器地址: http://localhost:8080"
echo ""
echo "查看日志: docker-compose logs -f"
echo "停止服务: docker-compose down"
echo "重启服务: docker-compose restart"
echo ""

