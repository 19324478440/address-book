#include <iostream>
#include <string>
#include <vector>
#include <sstream>
#include <algorithm>
#include <cstdlib>
#include "httplib.h"
#include <json/json.h>
#include <mysql_driver.h>
#include <mysql_connection.h>
#include <cppconn/driver.h>
#include <cppconn/exception.h>
#include <cppconn/resultset.h>
#include <cppconn/statement.h>
#include <cppconn/prepared_statement.h>

using namespace std;
using namespace sql;

#define MAX_CONTACTS 1000

struct Person {
    string name;
    int sex;
    int age;
    string phone;
    string home;
};

// MySQL数据库连接配置（可通过环境变量覆盖）
string DB_HOST = getenv("DB_HOST") ? getenv("DB_HOST") : "localhost";
string DB_USER = getenv("DB_USER") ? getenv("DB_USER") : "root";
string DB_PASS = getenv("DB_PASS") ? getenv("DB_PASS") : "root";
string DB_NAME = getenv("DB_NAME") ? getenv("DB_NAME") : "addressbook";
string SERVER_HOST = getenv("SERVER_HOST") ? getenv("SERVER_HOST") : "0.0.0.0";
string SERVER_PORT = getenv("SERVER_PORT") ? getenv("SERVER_PORT") : "8080";

// 获取数据库连接
Connection* getConnection() {
    try {
        Driver *driver = get_driver_instance();
        string connectionString = "tcp://" + DB_HOST + ":3306";
        Connection *con = driver->connect(connectionString, DB_USER, DB_PASS);
        con->setSchema(DB_NAME);
        return con;
    } catch (SQLException &e) {
        cerr << "数据库连接失败: " << e.what() << endl;
        return nullptr;
    }
}

// 初始化数据库表
void initDatabase() {
    try {
        Driver *driver = get_driver_instance();
        string connectionString = "tcp://" + DB_HOST + ":3306";
        Connection *con = driver->connect(connectionString, DB_USER, DB_PASS);
        Statement *stmt = con->createStatement();
        
        // 创建数据库（如果不存在）
        stmt->execute("CREATE DATABASE IF NOT EXISTS " + DB_NAME);
        con->setSchema(DB_NAME);
        
        // 创建表（如果不存在）
        string createTable = "CREATE TABLE IF NOT EXISTS contacts ("
                            "id INT AUTO_INCREMENT PRIMARY KEY,"
                            "name VARCHAR(100) NOT NULL,"
                            "sex INT NOT NULL,"
                            "age INT NOT NULL,"
                            "phone VARCHAR(20),"
                            "home VARCHAR(200),"
                            "created_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP,"
                            "updated_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP,"
                            "UNIQUE KEY unique_name (name)"
                            ") ENGINE=InnoDB DEFAULT CHARSET=utf8mb4";
        stmt->execute(createTable);
        
        delete stmt;
        delete con;
        cout << "数据库初始化成功 - " << DB_NAME << "@" << DB_HOST << endl;
    } catch (SQLException &e) {
        cerr << "数据库初始化失败: " << e.what() << endl;
        cerr << "请确保MySQL服务正在运行，并且用户 " << DB_USER << " 有创建数据库的权限" << endl;
    }
}

// 获取所有联系人
vector<Person> getAllContacts() {
    vector<Person> contacts;
    Connection *con = getConnection();
    if (!con) return contacts;
    
    try {
        Statement *stmt = con->createStatement();
        ResultSet *res = stmt->executeQuery("SELECT name, sex, age, phone, home FROM contacts ORDER BY id");
        
        while (res->next()) {
            Person p;
            p.name = res->getString("name");
            p.sex = res->getInt("sex");
            p.age = res->getInt("age");
            p.phone = res->getString("phone");
            p.home = res->getString("home");
            contacts.push_back(p);
        }
        
        delete res;
        delete stmt;
    } catch (SQLException &e) {
        cerr << "查询失败: " << e.what() << endl;
    }
    
    delete con;
    return contacts;
}

// 添加联系人
bool addContact(const Person& p) {
    Connection *con = getConnection();
    if (!con) return false;
    
    try {
        PreparedStatement *pstmt = con->prepareStatement(
            "INSERT INTO contacts (name, sex, age, phone, home) VALUES (?, ?, ?, ?, ?)"
        );
        pstmt->setString(1, p.name);
        pstmt->setInt(2, p.sex);
        pstmt->setInt(3, p.age);
        pstmt->setString(4, p.phone);
        pstmt->setString(5, p.home);
        pstmt->execute();
        
        delete pstmt;
        delete con;
        return true;
    } catch (SQLException &e) {
        cerr << "添加失败: " << e.what() << endl;
        delete con;
        return false;
    }
}

// 查找联系人
Person findContact(const string& name) {
    Person p;
    Connection *con = getConnection();
    if (!con) return p;
    
    try {
        PreparedStatement *pstmt = con->prepareStatement(
            "SELECT name, sex, age, phone, home FROM contacts WHERE name = ?"
        );
        pstmt->setString(1, name);
        ResultSet *res = pstmt->executeQuery();
        
        if (res->next()) {
            p.name = res->getString("name");
            p.sex = res->getInt("sex");
            p.age = res->getInt("age");
            p.phone = res->getString("phone");
            p.home = res->getString("home");
        }
        
        delete res;
        delete pstmt;
    } catch (SQLException &e) {
        cerr << "查找失败: " << e.what() << endl;
    }
    
    delete con;
    return p;
}

// 删除联系人
bool deleteContact(const string& name) {
    Connection *con = getConnection();
    if (!con) return false;
    
    try {
        PreparedStatement *pstmt = con->prepareStatement(
            "DELETE FROM contacts WHERE name = ?"
        );
        pstmt->setString(1, name);
        int rows = pstmt->executeUpdate();
        
        delete pstmt;
        delete con;
        return rows > 0;
    } catch (SQLException &e) {
        cerr << "删除失败: " << e.what() << endl;
        delete con;
        return false;
    }
}

// 修改联系人
bool updateContact(const string& oldName, const Person& p) {
    Connection *con = getConnection();
    if (!con) return false;
    
    try {
        PreparedStatement *pstmt = con->prepareStatement(
            "UPDATE contacts SET name = ?, sex = ?, age = ?, phone = ?, home = ? WHERE name = ?"
        );
        pstmt->setString(1, p.name);
        pstmt->setInt(2, p.sex);
        pstmt->setInt(3, p.age);
        pstmt->setString(4, p.phone);
        pstmt->setString(5, p.home);
        pstmt->setString(6, oldName);
        int rows = pstmt->executeUpdate();
        
        delete pstmt;
        delete con;
        return rows > 0;
    } catch (SQLException &e) {
        cerr << "修改失败: " << e.what() << endl;
        delete con;
        return false;
    }
}

// 清空所有联系人
bool clearAllContacts() {
    Connection *con = getConnection();
    if (!con) return false;
    
    try {
        Statement *stmt = con->createStatement();
        stmt->execute("DELETE FROM contacts");
        
        delete stmt;
        delete con;
        return true;
    } catch (SQLException &e) {
        cerr << "清空失败: " << e.what() << endl;
        delete con;
        return false;
    }
}

// 获取联系人数量
int getContactCount() {
    Connection *con = getConnection();
    if (!con) return 0;
    
    try {
        Statement *stmt = con->createStatement();
        ResultSet *res = stmt->executeQuery("SELECT COUNT(*) as count FROM contacts");
        
        int count = 0;
        if (res->next()) {
            count = res->getInt("count");
        }
        
        delete res;
        delete stmt;
        delete con;
        return count;
    } catch (SQLException &e) {
        cerr << "查询数量失败: " << e.what() << endl;
        delete con;
        return 0;
    }
}

int main() {
    // 初始化数据库
    initDatabase();
    
    httplib::Server svr;
    
    // 启用CORS
    svr.set_default_headers({
        {"Access-Control-Allow-Origin", "*"},
        {"Access-Control-Allow-Methods", "GET, POST, PUT, DELETE, OPTIONS"},
        {"Access-Control-Allow-Headers", "Content-Type"}
    });
    
    // 处理OPTIONS请求（CORS预检）
    svr.Options(".*", [](const httplib::Request&, httplib::Response& res) {
        return;
    });
    
    // 获取所有联系人
    svr.Get("/api/contacts", [](const httplib::Request&, httplib::Response& res) {
        vector<Person> contacts = getAllContacts();
        
        Json::Value root;
        root["size"] = (int)contacts.size();
        
        Json::Value contactsArray(Json::arrayValue);
        for (const auto& p : contacts) {
            Json::Value contact;
            contact["name"] = p.name;
            contact["sex"] = p.sex;
            contact["age"] = p.age;
            contact["phone"] = p.phone;
            contact["home"] = p.home;
            contactsArray.append(contact);
        }
        root["contacts"] = contactsArray;
        
        Json::StreamWriterBuilder builder;
        res.set_content(Json::writeString(builder, root), "application/json");
    });
    
    // 添加联系人
    svr.Post("/api/contacts", [](const httplib::Request& req, httplib::Response& res) {
        if (getContactCount() >= MAX_CONTACTS) {
            res.status = 400;
            res.set_content("{\"error\":\"人数已满\"}", "application/json");
            return;
        }
        
        Json::Value root;
        Json::Reader reader;
        if (!reader.parse(req.body, root)) {
            res.status = 400;
            res.set_content("{\"error\":\"无效的JSON数据\"}", "application/json");
            return;
        }
        
        Person p;
        p.name = root["name"].asString();
        p.sex = root["sex"].asInt();
        p.age = root["age"].asInt();
        p.phone = root["phone"].asString();
        p.home = root["home"].asString();
        
        if (addContact(p)) {
            res.set_content("{\"success\":true,\"message\":\"添加成功\"}", "application/json");
        } else {
            res.status = 400;
            res.set_content("{\"error\":\"添加失败，可能姓名已存在\"}", "application/json");
        }
    });
    
    // 查找联系人
    svr.Get("/api/contacts/search", [](const httplib::Request& req, httplib::Response& res) {
        string name = req.get_param_value("name");
        Person p = findContact(name);
        
        Json::Value root;
        if (!p.name.empty()) {
            root["found"] = true;
            root["name"] = p.name;
            root["sex"] = p.sex;
            root["age"] = p.age;
            root["phone"] = p.phone;
            root["home"] = p.home;
        } else {
            root["found"] = false;
            root["error"] = "查无此人";
        }
        
        Json::StreamWriterBuilder builder;
        res.set_content(Json::writeString(builder, root), "application/json");
    });
    
    // 删除联系人
    svr.Delete("/api/contacts", [](const httplib::Request& req, httplib::Response& res) {
        string name = req.get_param_value("name");
        
        Json::Value root;
        if (deleteContact(name)) {
            root["success"] = true;
            root["message"] = "删除成功";
        } else {
            root["success"] = false;
            root["error"] = "查无此人";
        }
        
        Json::StreamWriterBuilder builder;
        res.set_content(Json::writeString(builder, root), "application/json");
    });
    
    // 修改联系人
    svr.Put("/api/contacts", [](const httplib::Request& req, httplib::Response& res) {
        Json::Value root;
        Json::Reader reader;
        if (!reader.parse(req.body, root)) {
            res.status = 400;
            res.set_content("{\"error\":\"无效的JSON数据\"}", "application/json");
            return;
        }
        
        string oldName = root["oldName"].asString();
        Person p;
        p.name = root["name"].asString();
        p.sex = root["sex"].asInt();
        p.age = root["age"].asInt();
        p.phone = root["phone"].asString();
        p.home = root["home"].asString();
        
        Json::Value response;
        if (updateContact(oldName, p)) {
            response["success"] = true;
            response["message"] = "修改成功";
        } else {
            response["success"] = false;
            response["error"] = "查无此人";
        }
        
        Json::StreamWriterBuilder builder;
        res.set_content(Json::writeString(builder, response), "application/json");
    });
    
    // 清空联系人
    svr.Delete("/api/contacts/clear", [](const httplib::Request&, httplib::Response& res) {
        if (clearAllContacts()) {
            res.set_content("{\"success\":true,\"message\":\"已完成清空\"}", "application/json");
        } else {
            res.status = 500;
            res.set_content("{\"error\":\"清空失败\"}", "application/json");
        }
    });
    
    int port = stoi(SERVER_PORT);
    cout << "服务器启动在 http://" << SERVER_HOST << ":" << port << endl;
    svr.listen(SERVER_HOST.c_str(), port);
    
    return 0;
}
