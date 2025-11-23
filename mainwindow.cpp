#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QHeaderView>
#include <QGroupBox>
#include <QAbstractItemView>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , networkManager(new QNetworkAccessManager(this))
    , serverUrl("http://localhost:8080")
{
    setupUI();
    connect(networkManager, &QNetworkAccessManager::finished, this, &MainWindow::onReplyFinished);
    refreshContacts();
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::setupUI()
{
    ui->setupUi(this);
    setWindowTitle("通讯录管理系统");
    resize(1000, 700);
    
    QWidget *centralWidget = new QWidget(this);
    setCentralWidget(centralWidget);
    
    QVBoxLayout *mainLayout = new QVBoxLayout(centralWidget);
    
    // 标题
    QLabel *titleLabel = new QLabel("通讯录管理系统", this);
    titleLabel->setStyleSheet("font-size: 24px; font-weight: bold; padding: 10px;");
    titleLabel->setAlignment(Qt::AlignCenter);
    mainLayout->addWidget(titleLabel);
    
    // 输入区域
    QGroupBox *inputGroup = new QGroupBox("联系人信息", this);
    QGridLayout *inputLayout = new QGridLayout(inputGroup);
    
    inputLayout->addWidget(new QLabel("姓名:"), 0, 0);
    ui->nameEdit = new QLineEdit(this);
    inputLayout->addWidget(ui->nameEdit, 0, 1);
    
    inputLayout->addWidget(new QLabel("性别:"), 0, 2);
    ui->sexCombo = new QComboBox(this);
    ui->sexCombo->addItem("男", 1);
    ui->sexCombo->addItem("女", 2);
    inputLayout->addWidget(ui->sexCombo, 0, 3);
    
    inputLayout->addWidget(new QLabel("年龄:"), 1, 0);
    ui->ageSpin = new QSpinBox(this);
    ui->ageSpin->setRange(1, 150);
    inputLayout->addWidget(ui->ageSpin, 1, 1);
    
    inputLayout->addWidget(new QLabel("电话:"), 1, 2);
    ui->phoneEdit = new QLineEdit(this);
    inputLayout->addWidget(ui->phoneEdit, 1, 3);
    
    inputLayout->addWidget(new QLabel("住址:"), 2, 0);
    ui->homeEdit = new QLineEdit(this);
    inputLayout->addWidget(ui->homeEdit, 2, 1, 1, 3);
    
    mainLayout->addWidget(inputGroup);
    
    // 按钮区域
    QHBoxLayout *buttonLayout = new QHBoxLayout();
    
    ui->addBtn = new QPushButton("添加联系人", this);
    ui->modifyBtn = new QPushButton("修改联系人", this);
    ui->deleteBtn = new QPushButton("删除联系人", this);
    ui->findBtn = new QPushButton("查找联系人", this);
    ui->showBtn = new QPushButton("显示所有", this);
    ui->clearBtn = new QPushButton("清空所有", this);
    ui->cancelBtn = new QPushButton("取消", this);
    
    ui->modifyBtn->setEnabled(false);
    ui->cancelBtn->setEnabled(false);
    
    buttonLayout->addWidget(ui->addBtn);
    buttonLayout->addWidget(ui->modifyBtn);
    buttonLayout->addWidget(ui->deleteBtn);
    buttonLayout->addWidget(ui->findBtn);
    buttonLayout->addWidget(ui->showBtn);
    buttonLayout->addWidget(ui->clearBtn);
    buttonLayout->addWidget(ui->cancelBtn);
    buttonLayout->addStretch();
    
    mainLayout->addLayout(buttonLayout);
    
    // 表格区域
    QGroupBox *tableGroup = new QGroupBox("联系人列表", this);
    QVBoxLayout *tableLayout = new QVBoxLayout(tableGroup);
    
    ui->tableWidget = new QTableWidget(this);
    ui->tableWidget->setColumnCount(5);
    QStringList headers;
    headers << "姓名" << "性别" << "年龄" << "电话" << "住址";
    ui->tableWidget->setHorizontalHeaderLabels(headers);
    ui->tableWidget->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->tableWidget->setEditTriggers(QAbstractItemView::NoEditTriggers);
    ui->tableWidget->horizontalHeader()->setStretchLastSection(true);
    
    tableLayout->addWidget(ui->tableWidget);
    mainLayout->addWidget(tableGroup);
    
    // 连接信号
    connect(ui->addBtn, &QPushButton::clicked, this, &MainWindow::onAddContact);
    connect(ui->modifyBtn, &QPushButton::clicked, this, &MainWindow::onModifyContact);
    connect(ui->deleteBtn, &QPushButton::clicked, this, &MainWindow::onDeleteContact);
    connect(ui->findBtn, &QPushButton::clicked, this, &MainWindow::onFindContact);
    connect(ui->showBtn, &QPushButton::clicked, this, &MainWindow::onShowContacts);
    connect(ui->clearBtn, &QPushButton::clicked, this, &MainWindow::onClearContacts);
    connect(ui->cancelBtn, &QPushButton::clicked, this, [this]() {
        setModifyMode(false);
        clearInputFields();
    });
    connect(ui->tableWidget, &QTableWidget::itemClicked, this, &MainWindow::onTableItemClicked);
}

void MainWindow::onAddContact()
{
    QString name = ui->nameEdit->text().trimmed();
    if (name.isEmpty()) {
        showMessage("错误", "请输入姓名");
        return;
    }
    
    int sex = ui->sexCombo->currentData().toInt();
    int age = ui->ageSpin->value();
    QString phone = ui->phoneEdit->text().trimmed();
    QString home = ui->homeEdit->text().trimmed();
    
    QJsonObject json;
    json["name"] = name;
    json["sex"] = sex;
    json["age"] = age;
    json["phone"] = phone;
    json["home"] = home;
    
    QJsonDocument doc(json);
    QByteArray data = doc.toJson();
    
    QNetworkRequest request(QUrl(serverUrl + "/api/contacts"));
    request.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");
    
    QNetworkReply *reply = networkManager->post(request, data);
    reply->setProperty("action", "add");
}

void MainWindow::onModifyContact()
{
    QString oldName = ui->nameEdit->property("oldName").toString();
    if (oldName.isEmpty()) {
        showMessage("错误", "请先选择要修改的联系人");
        return;
    }
    
    QString name = ui->nameEdit->text().trimmed();
    if (name.isEmpty()) {
        showMessage("错误", "请输入姓名");
        return;
    }
    
    int sex = ui->sexCombo->currentData().toInt();
    int age = ui->ageSpin->value();
    QString phone = ui->phoneEdit->text().trimmed();
    QString home = ui->homeEdit->text().trimmed();
    
    QJsonObject json;
    json["oldName"] = oldName;
    json["name"] = name;
    json["sex"] = sex;
    json["age"] = age;
    json["phone"] = phone;
    json["home"] = home;
    
    QJsonDocument doc(json);
    QByteArray data = doc.toJson();
    
    QNetworkRequest request(QUrl(serverUrl + "/api/contacts"));
    request.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");
    
    QNetworkReply *reply = networkManager->put(request, data);
    reply->setProperty("action", "modify");
}

void MainWindow::onDeleteContact()
{
    QString name = ui->nameEdit->text().trimmed();
    if (name.isEmpty()) {
        showMessage("错误", "请输入要删除的联系人姓名");
        return;
    }
    
    int ret = QMessageBox::question(this, "确认删除", 
                                    QString("确定要删除联系人 \"%1\" 吗?").arg(name),
                                    QMessageBox::Yes | QMessageBox::No);
    if (ret != QMessageBox::Yes) {
        return;
    }
    
    QUrl url(serverUrl + "/api/contacts");
    QUrlQuery query;
    query.addQueryItem("name", name);
    url.setQuery(query);
    
    QNetworkRequest request(url);
    QNetworkReply *reply = networkManager->deleteResource(request);
    reply->setProperty("action", "delete");
}

void MainWindow::onFindContact()
{
    QString name = ui->nameEdit->text().trimmed();
    if (name.isEmpty()) {
        showMessage("错误", "请输入要查找的联系人姓名");
        return;
    }
    
    QUrl url(serverUrl + "/api/contacts/search");
    QUrlQuery query;
    query.addQueryItem("name", name);
    url.setQuery(query);
    
    QNetworkRequest request(url);
    QNetworkReply *reply = networkManager->get(request);
    reply->setProperty("action", "find");
}

void MainWindow::onShowContacts()
{
    refreshContacts();
}

void MainWindow::onClearContacts()
{
    int ret = QMessageBox::question(this, "确认清空", 
                                    "确定要清空所有联系人吗?此操作不可恢复!",
                                    QMessageBox::Yes | QMessageBox::No);
    if (ret != QMessageBox::Yes) {
        return;
    }
    
    QNetworkRequest request(QUrl(serverUrl + "/api/contacts/clear"));
    QNetworkReply *reply = networkManager->deleteResource(request);
    reply->setProperty("action", "clear");
}

void MainWindow::onReplyFinished(QNetworkReply *reply)
{
    if (reply->error() != QNetworkReply::NoError) {
        showMessage("网络错误", reply->errorString());
        reply->deleteLater();
        return;
    }
    
    QByteArray data = reply->readAll();
    QJsonDocument doc = QJsonDocument::fromJson(data);
    QJsonObject json = doc.object();
    
    QString action = reply->property("action").toString();
    
    if (action == "add") {
        if (json.contains("success") && json["success"].toBool()) {
            showMessage("成功", json["message"].toString());
            clearInputFields();
            refreshContacts();
        } else {
            showMessage("错误", json["error"].toString());
        }
    }
    else if (action == "modify") {
        if (json.contains("success") && json["success"].toBool()) {
            showMessage("成功", json["message"].toString());
            setModifyMode(false);
            clearInputFields();
            refreshContacts();
        } else {
            showMessage("错误", json["error"].toString());
        }
    }
    else if (action == "delete") {
        if (json.contains("success") && json["success"].toBool()) {
            showMessage("成功", json["message"].toString());
            clearInputFields();
            refreshContacts();
        } else {
            showMessage("错误", json["error"].toString());
        }
    }
    else if (action == "find") {
        if (json["found"].toBool()) {
            fillInputFields(
                json["name"].toString(),
                json["sex"].toInt(),
                json["age"].toInt(),
                json["phone"].toString(),
                json["home"].toString()
            );
            showMessage("查找成功", "已找到该联系人");
        } else {
            showMessage("查找失败", json["error"].toString());
            clearInputFields();
        }
    }
    else if (action == "clear") {
        if (json.contains("success") && json["success"].toBool()) {
            showMessage("成功", json["message"].toString());
            clearInputFields();
            refreshContacts();
        }
    }
    else if (action == "refresh") {
        ui->tableWidget->setRowCount(0);
        
        if (json.contains("contacts")) {
            QJsonArray contacts = json["contacts"].toArray();
            ui->tableWidget->setRowCount(contacts.size());
            
            for (int i = 0; i < contacts.size(); i++) {
                QJsonObject contact = contacts[i].toObject();
                ui->tableWidget->setItem(i, 0, new QTableWidgetItem(contact["name"].toString()));
                ui->tableWidget->setItem(i, 1, new QTableWidgetItem(contact["sex"].toInt() == 1 ? "男" : "女"));
                ui->tableWidget->setItem(i, 2, new QTableWidgetItem(QString::number(contact["age"].toInt())));
                ui->tableWidget->setItem(i, 3, new QTableWidgetItem(contact["phone"].toString()));
                ui->tableWidget->setItem(i, 4, new QTableWidgetItem(contact["home"].toString()));
            }
        }
    }
    
    reply->deleteLater();
}

void MainWindow::onTableItemClicked(int row, int column)
{
    Q_UNUSED(column);
    
    QString name = ui->tableWidget->item(row, 0)->text();
    QString sexStr = ui->tableWidget->item(row, 1)->text();
    int age = ui->tableWidget->item(row, 2)->text().toInt();
    QString phone = ui->tableWidget->item(row, 3)->text();
    QString home = ui->tableWidget->item(row, 4)->text();
    
    int sex = (sexStr == "男") ? 1 : 2;
    fillInputFields(name, sex, age, phone, home);
    ui->nameEdit->setProperty("oldName", name);
    setModifyMode(true);
}

void MainWindow::refreshContacts()
{
    QNetworkRequest request(QUrl(serverUrl + "/api/contacts"));
    QNetworkReply *reply = networkManager->get(request);
    reply->setProperty("action", "refresh");
}

void MainWindow::showMessage(const QString &title, const QString &message)
{
    QMessageBox::information(this, title, message);
}

void MainWindow::clearInputFields()
{
    ui->nameEdit->clear();
    ui->nameEdit->setProperty("oldName", QVariant());
    ui->sexCombo->setCurrentIndex(0);
    ui->ageSpin->setValue(1);
    ui->phoneEdit->clear();
    ui->homeEdit->clear();
}

void MainWindow::fillInputFields(const QString &name, int sex, int age, const QString &phone, const QString &home)
{
    ui->nameEdit->setText(name);
    ui->nameEdit->setProperty("oldName", name);
    ui->sexCombo->setCurrentIndex(sex - 1);
    ui->ageSpin->setValue(age);
    ui->phoneEdit->setText(phone);
    ui->homeEdit->setText(home);
}

void MainWindow::setModifyMode(bool enabled)
{
    ui->modifyBtn->setEnabled(enabled);
    ui->cancelBtn->setEnabled(enabled);
    ui->addBtn->setEnabled(!enabled);
}

