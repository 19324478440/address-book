# 使用Ubuntu作为基础镜像
FROM ubuntu:22.04

# 设置环境变量
ENV DEBIAN_FRONTEND=noninteractive

# 安装必要的工具和库
RUN apt-get update && apt-get install -y \
    build-essential \
    cmake \
    g++ \
    libmysqlcppconn-dev \
    libmysqlclient-dev \
    libjsoncpp-dev \
    wget \
    git \
    && rm -rf /var/lib/apt/lists/*

# 下载cpp-httplib
RUN mkdir -p /app/include && \
    wget -O /app/include/httplib.h https://raw.githubusercontent.com/yhirose/cpp-httplib/master/httplib.h

# 设置工作目录
WORKDIR /app

# 复制源代码
COPY server.cpp /app/
COPY init_database.sql /app/
COPY CMakeLists.txt /app/

# 编译服务器
RUN mkdir build && cd build && \
    cmake .. && \
    make

# 暴露端口
EXPOSE 8080

# 启动命令
CMD ["./build/AddressBookServer"]

