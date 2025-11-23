-- 创建数据库
CREATE DATABASE IF NOT EXISTS addressbook DEFAULT CHARACTER SET utf8mb4 COLLATE utf8mb4_unicode_ci;

-- 使用数据库
USE addressbook;

-- 创建联系人表
CREATE TABLE IF NOT EXISTS contacts (
    id INT AUTO_INCREMENT PRIMARY KEY,
    name VARCHAR(100) NOT NULL,
    sex INT NOT NULL COMMENT '1-男, 2-女',
    age INT NOT NULL,
    phone VARCHAR(20),
    home VARCHAR(200),
    created_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP,
    updated_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP,
    UNIQUE KEY unique_name (name)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COMMENT='通讯录联系人表';

-- 插入示例数据（可选）
-- INSERT INTO contacts (name, sex, age, phone, home) VALUES
-- ('张三', 1, 25, '13800138000', '北京市朝阳区'),
-- ('李四', 2, 30, '13900139000', '上海市浦东新区');

