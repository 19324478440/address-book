#!/bin/bash

# 腾讯云服务器一键部署脚本
# 使用方法: ./deploy_tencent.sh user@server-ip

if [ -z "$1" ]; then
    echo "使用方法: ./deploy_tencent.sh user@server-ip"
    echo "示例: ./deploy_tencent.sh root@123.456.789.0"
    exit 1
fi

SERVER=$1
REMOTE_DIR="/opt/addressbook"

echo "========================================="
echo "正在部署到腾讯云服务器..."
echo "服务器: $SERVER"
echo "========================================="

# 上传文件
echo "上传文件到服务器..."
rsync -avz --exclude='.git' --exclude='build' --exclude='*.o' --exclude='*.exe' \
    ./ $SERVER:$REMOTE_DIR/

# 在服务器上执行部署
echo "在服务器上部署..."
ssh $SERVER << EOF
cd $REMOTE_DIR
if ! command -v docker &> /dev/null; then
    echo "安装Docker..."
    curl -fsSL https://get.docker.com | sh
fi
if ! command -v docker-compose &> /dev/null; then
    echo "安装docker-compose..."
    pip3 install docker-compose || apt-get install -y docker-compose
fi
chmod +x deploy.sh
./deploy.sh
EOF

echo ""
echo "========================================="
echo "部署完成！"
echo "========================================="
echo "服务器地址: http://$(echo $SERVER | cut -d'@' -f2):8080"

