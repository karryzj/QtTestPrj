#include "mainwindow.h"
#include "logindialog.h"

#include <QVBoxLayout>
#include <QWidget>
#include <QDateTime>

MainWindow::MainWindow(const QString &username, QWidget *parent)
    : QMainWindow(parent)
{
    setWindowTitle("主界面");
    setFixedSize(600, 400);
    setObjectName("MainWindow");
    setupUI(username);
}

void MainWindow::setupUI(const QString &username)
{
    auto *central = new QWidget(this);
    setCentralWidget(central);

    auto *layout = new QVBoxLayout(central);
    layout->setContentsMargins(60, 60, 60, 60);
    layout->setSpacing(20);
    layout->setAlignment(Qt::AlignCenter);

    // Avatar placeholder
    QLabel *avatarLabel = new QLabel(this);
    avatarLabel->setObjectName("AvatarLabel");
    avatarLabel->setFixedSize(80, 80);
    avatarLabel->setAlignment(Qt::AlignCenter);
    avatarLabel->setText(username.left(1).toUpper());
    layout->addWidget(avatarLabel, 0, Qt::AlignCenter);

    // Welcome message
    m_welcomeLabel = new QLabel(
        QString("欢迎您，<b>%1</b>！").arg(username), this);
    m_welcomeLabel->setObjectName("WelcomeLabel");
    m_welcomeLabel->setAlignment(Qt::AlignCenter);
    layout->addWidget(m_welcomeLabel);

    // Login time
    QLabel *timeLabel = new QLabel(
        QString("登录时间：%1")
            .arg(QDateTime::currentDateTime().toString("yyyy-MM-dd HH:mm:ss")),
        this);
    timeLabel->setObjectName("TimeLabel");
    timeLabel->setAlignment(Qt::AlignCenter);
    layout->addWidget(timeLabel);

    layout->addSpacing(20);

    // Logout button
    m_logoutButton = new QPushButton("退出登录", this);
    m_logoutButton->setObjectName("LogoutButton");
    m_logoutButton->setFixedSize(160, 42);
    layout->addWidget(m_logoutButton, 0, Qt::AlignCenter);

    connect(m_logoutButton, &QPushButton::clicked, this, &MainWindow::onLogoutClicked);
}

void MainWindow::onLogoutClicked()
{
    auto *loginDlg = new LoginDialog();
    loginDlg->show();
    close();
}
