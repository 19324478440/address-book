# 通讯录管理系统

基于C++的通讯录管理系统，使用Qt作为前端，C++ HTTP服务器作为后端，MySQL作为数据库。

## 项目结构

```
.
├── server.cpp              # C++后端服务器
├── AddressBookClient.pro   # Qt前端项目文件
├── main.cpp                # Qt应用入口
├── mainwindow.h            # Qt主窗口头文件
├── mainwindow.cpp          # Qt主窗口实现
├── init_database.sql       # 数据库初始化脚本
├── CMakeLists.txt          # 后端编译配置
├── Dockerfile              # Docker镜像配置
├── docker-compose.yml      # Docker编排配置
├── deploy.sh               # 本地部署脚本
├── deploy_tencent.sh       # 腾讯云部署脚本
├── .github/workflows/      # GitHub Actions自动部署
└── README.md               # 本文件
```

## 环境要求

### 后端服务器
- C++11或更高版本
- MySQL Server 5.7+ 或 MySQL 8.0+
- MySQL Connector/C++ (libmysqlcppconn)
- cpp-httplib (单头文件HTTP库)
- jsoncpp (JSON处理库)

### Qt前端
- Qt 5.12或更高版本
- Qt Creator或qmake

### 数据库
- MySQL Server

## 安装步骤

### 1. 安装MySQL

**Windows:**
- 下载并安装MySQL Server: https://dev.mysql.com/downloads/mysql/
- 记住root密码

**Linux (Ubuntu/Debian):**
```bash
sudo apt-get update
sudo apt-get install mysql-server
sudo mysql_secure_installation
```

### 2. 安装MySQL Connector/C++

**Windows:**
- 下载: https://dev.mysql.com/downloads/connector/cpp/
- 解压并设置环境变量

**Linux:**
```bash
sudo apt-get install libmysqlcppconn-dev
```

### 3. 安装依赖库

**cpp-httplib:**
```bash
# 下载单头文件
wget https://raw.githubusercontent.com/yhirose/cpp-httplib/master/httplib.h
# 或手动下载到项目目录
```

**jsoncpp:**
```bash
# Linux
sudo apt-get install libjsoncpp-dev

# Windows: 使用vcpkg或手动编译
```

### 4. 初始化数据库

```bash
mysql -u root -p < init_database.sql
```

或者手动执行SQL脚本：
```sql
CREATE DATABASE addressbook;
USE addressbook;
-- 执行init_database.sql中的表创建语句
```

### 5. 配置数据库连接

编辑 `server.cpp`，修改数据库连接信息：
```cpp
const string DB_HOST = "localhost";
const string DB_USER = "root";
const string DB_PASS = "your_password";  // 修改为你的MySQL密码
const string DB_NAME = "addressbook";
```

## 编译和运行

### 编译后端服务器

**使用CMake:**
```bash
mkdir build
cd build
cmake ..
make
# Windows: cmake --build . --config Release
```

**手动编译 (Linux):**
```bash
g++ -std=c++11 server.cpp -o server \
    -I/usr/include/cppconn \
    -lmysqlcppconn -lmysqlclient -lpthread \
    -ljsoncpp
```

**手动编译 (Windows):**
```cmd
g++ -std=c++11 server.cpp -o server.exe ^
    -IC:/mysql-connector-c++/include ^
    -LC:/mysql-connector-c++/lib ^
    -lmysqlcppconn -lmysqlclient -lws2_32 ^
    -ljsoncpp
```

### 编译Qt前端

**使用Qt Creator:**
1. 打开 `AddressBookClient.pro`
2. 配置Kit（选择Qt版本）
3. 点击"构建"按钮

**使用命令行:**
```bash
qmake AddressBookClient.pro
make
# Windows: nmake 或 mingw32-make
```

### 运行

1. **启动后端服务器:**
```bash
./server
# Windows: server.exe
```

服务器将在 `http://localhost:8080` 启动

2. **运行Qt前端:**
```bash
./AddressBookClient
# Windows: AddressBookClient.exe
```

## 功能说明

- ✅ 添加联系人
- ✅ 显示所有联系人
- ✅ 删除联系人
- ✅ 查找联系人
- ✅ 修改联系人
- ✅ 清空所有联系人
- ✅ 数据持久化（MySQL数据库）

## API接口

### GET /api/contacts
获取所有联系人

### POST /api/contacts
添加联系人
```json
{
  "name": "张三",
  "sex": 1,
  "age": 25,
  "phone": "13800138000",
  "home": "北京市"
}
```

### GET /api/contacts/search?name=张三
查找联系人

### DELETE /api/contacts?name=张三
删除联系人

### PUT /api/contacts
修改联系人
```json
{
  "oldName": "张三",
  "name": "张三",
  "sex": 1,
  "age": 26,
  "phone": "13800138000",
  "home": "北京市朝阳区"
}
```

### DELETE /api/contacts/clear
清空所有联系人

## 注意事项

1. 确保MySQL服务正在运行
2. 确保数据库已创建并初始化
3. 检查防火墙设置，确保8080端口可访问
4. 如果连接失败，检查数据库用户名和密码

## 故障排除

**数据库连接失败:**
- 检查MySQL服务是否运行
- 验证用户名和密码
- 检查数据库是否存在

**编译错误:**
- 确保所有依赖库已安装
- 检查头文件路径
- 检查库文件路径

**Qt编译错误:**
- 确保Qt已正确安装
- 检查.pro文件配置
- 确保Qt版本兼容

## 🚀 快速开始

> **📖 完整部署教程** → 查看 [部署教程.md](部署教程.md) - 使用宝塔面板，图形界面操作，超简单！

### 快速部署（3步）

1. **安装宝塔面板**（一行命令）
2. **上传代码**（文件管理器或Git）
3. **运行部署脚本**（终端执行 `./deploy.sh`）

详细步骤请查看 [部署教程.md](部署教程.md)

## GitHub仓库设置（可选）

**GitHub只需要做一件事：创建一个空仓库**

1. 登录 https://github.com
2. 点击 "+" → "New repository"
3. 仓库名字：`addressbook`
4. 选择 Public 或 Private
5. **不要勾选任何选项**
6. 点击 "Create repository"

**本地代码推送到GitHub：**
```bash
git init
git add .
git commit -m "Initial commit"
git remote add origin https://github.com/YOUR_USERNAME/addressbook.git
git branch -M main
git push -u origin main
```

详细步骤请查看 [部署教程.md](部署教程.md) 中的"本地代码推送到GitHub"部分

## 许可证

本项目仅供学习使用。

