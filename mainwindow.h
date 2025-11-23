#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QTableWidget>
#include <QLineEdit>
#include <QPushButton>
#include <QComboBox>
#include <QSpinBox>
#include <QMessageBox>
#include <QLabel>
#include <QGroupBox>
#include <QUrlQuery>

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void onAddContact();
    void onShowContacts();
    void onDeleteContact();
    void onFindContact();
    void onModifyContact();
    void onClearContacts();
    void onReplyFinished(QNetworkReply *reply);
    void onTableItemClicked(int row, int column);

private:
    Ui::MainWindow *ui;
    QNetworkAccessManager *networkManager;
    QString serverUrl;
    
    // UI控件
    QLineEdit *nameEdit;
    QComboBox *sexCombo;
    QSpinBox *ageSpin;
    QLineEdit *phoneEdit;
    QLineEdit *homeEdit;
    QPushButton *addBtn;
    QPushButton *modifyBtn;
    QPushButton *deleteBtn;
    QPushButton *findBtn;
    QPushButton *showBtn;
    QPushButton *clearBtn;
    QPushButton *cancelBtn;
    QTableWidget *tableWidget;
    
    void setupUI();
    void refreshContacts();
    void showMessage(const QString &title, const QString &message);
    void clearInputFields();
    void fillInputFields(const QString &name, int sex, int age, const QString &phone, const QString &home);
    void setModifyMode(bool enabled);
};

#endif // MAINWINDOW_H

