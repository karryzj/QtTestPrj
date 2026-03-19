#include "logindialog.h"
#include "mainwindow.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFormLayout>
#include <QMessageBox>
#include <QApplication>
#include <QSettings>
#include <QCryptographicHash>
#include <QFrame>

// Simple credential store — in a real app use a secure backend
static const QString ADMIN_USER     = "admin";
static const QString ADMIN_PASS_MD5 = QCryptographicHash::hash(
    "admin123", QCryptographicHash::Md5).toHex();

LoginDialog::LoginDialog(QWidget *parent)
    : QDialog(parent)
    , m_failedAttempts(0)
    , m_cooldownTimer(new QTimer(this))
    , m_cooldownSeconds(0)
{
    setWindowTitle("用户登录");
    setFixedSize(400, 480);
    setObjectName("LoginDialog");

    setupUI();
    setupConnections();

    // Restore saved username
    QSettings settings("QtLoginApp", "Login");
    if (settings.value("rememberMe", false).toBool()) {
        m_usernameEdit->setText(settings.value("username").toString());
        m_rememberMeCheck->setChecked(true);
        m_passwordEdit->setFocus();
    }
}

void LoginDialog::setupUI()
{
    auto *outerLayout = new QVBoxLayout(this);
    outerLayout->setContentsMargins(40, 30, 40, 30);
    outerLayout->setSpacing(0);

    // ── Title ──────────────────────────────────────────────
    m_titleLabel = new QLabel("欢迎登录", this);
    m_titleLabel->setObjectName("TitleLabel");
    m_titleLabel->setAlignment(Qt::AlignCenter);
    outerLayout->addWidget(m_titleLabel);
    outerLayout->addSpacing(8);

    QLabel *subtitleLabel = new QLabel("请输入您的账号和密码", this);
    subtitleLabel->setObjectName("SubtitleLabel");
    subtitleLabel->setAlignment(Qt::AlignCenter);
    outerLayout->addWidget(subtitleLabel);
    outerLayout->addSpacing(30);

    // ── Divider ───────────────────────────────────────────
    QFrame *divider = new QFrame(this);
    divider->setFrameShape(QFrame::HLine);
    divider->setObjectName("Divider");
    outerLayout->addWidget(divider);
    outerLayout->addSpacing(24);

    // ── Form ──────────────────────────────────────────────
    auto *formLayout = new QFormLayout();
    formLayout->setSpacing(16);
    formLayout->setLabelAlignment(Qt::AlignRight | Qt::AlignVCenter);

    m_usernameLabel = new QLabel("账号：", this);
    m_usernameEdit  = new QLineEdit(this);
    m_usernameEdit->setPlaceholderText("请输入用户名");
    m_usernameEdit->setMaxLength(32);
    m_usernameEdit->setObjectName("InputField");
    formLayout->addRow(m_usernameLabel, m_usernameEdit);

    m_passwordLabel = new QLabel("密码：", this);
    m_passwordEdit  = new QLineEdit(this);
    m_passwordEdit->setEchoMode(QLineEdit::Password);
    m_passwordEdit->setPlaceholderText("请输入密码");
    m_passwordEdit->setMaxLength(64);
    m_passwordEdit->setObjectName("InputField");
    formLayout->addRow(m_passwordLabel, m_passwordEdit);

    outerLayout->addLayout(formLayout);
    outerLayout->addSpacing(10);

    // ── Show password & remember me ───────────────────────
    auto *optRow = new QHBoxLayout();
    m_showPasswordCheck = new QCheckBox("显示密码", this);
    m_rememberMeCheck   = new QCheckBox("记住账号", this);
    optRow->addWidget(m_showPasswordCheck);
    optRow->addStretch();
    optRow->addWidget(m_rememberMeCheck);
    outerLayout->addLayout(optRow);
    outerLayout->addSpacing(16);

    // ── Error label ───────────────────────────────────────
    m_errorLabel = new QLabel(this);
    m_errorLabel->setObjectName("ErrorLabel");
    m_errorLabel->setAlignment(Qt::AlignCenter);
    m_errorLabel->setWordWrap(true);
    m_errorLabel->hide();
    outerLayout->addWidget(m_errorLabel);
    outerLayout->addSpacing(8);

    // ── Buttons ───────────────────────────────────────────
    auto *btnRow = new QHBoxLayout();
    btnRow->setSpacing(16);

    m_clearButton = new QPushButton("清空", this);
    m_clearButton->setObjectName("ClearButton");
    m_clearButton->setFixedHeight(42);

    m_loginButton = new QPushButton("登录", this);
    m_loginButton->setObjectName("LoginButton");
    m_loginButton->setFixedHeight(42);
    m_loginButton->setDefault(true);

    btnRow->addWidget(m_clearButton);
    btnRow->addWidget(m_loginButton);
    outerLayout->addLayout(btnRow);

    outerLayout->addStretch();

    // Hint
    QLabel *hintLabel = new QLabel("提示：默认账号 admin，密码 admin123", this);
    hintLabel->setObjectName("HintLabel");
    hintLabel->setAlignment(Qt::AlignCenter);
    outerLayout->addWidget(hintLabel);
}

void LoginDialog::setupConnections()
{
    connect(m_loginButton,       &QPushButton::clicked,
            this,                &LoginDialog::onLoginClicked);
    connect(m_clearButton,       &QPushButton::clicked,
            this,                &LoginDialog::onClearClicked);
    connect(m_showPasswordCheck, &QCheckBox::toggled,
            this,                &LoginDialog::togglePasswordVisibility);
    connect(m_usernameEdit,      &QLineEdit::returnPressed,
            m_passwordEdit,      QOverload<>::of(&QLineEdit::setFocus));
    connect(m_passwordEdit,      &QLineEdit::returnPressed,
            this,                &LoginDialog::onLoginClicked);

    // Cooldown tick
    m_cooldownTimer->setInterval(1000);
    connect(m_cooldownTimer, &QTimer::timeout,
            this,            &LoginDialog::onLoginAttemptCooldown);
}

void LoginDialog::onLoginClicked()
{
    clearError();

    if (!validateInput())
        return;

    const QString username = m_usernameEdit->text().trimmed();
    const QString password = m_passwordEdit->text();

    if (authenticate(username, password)) {
        // Persist settings
        QSettings settings("QtLoginApp", "Login");
        settings.setValue("rememberMe", m_rememberMeCheck->isChecked());
        if (m_rememberMeCheck->isChecked())
            settings.setValue("username", username);
        else
            settings.remove("username");

        m_failedAttempts = 0;

        auto *mainWin = new MainWindow(username);
        mainWin->show();
        accept(); // close dialog
    } else {
        ++m_failedAttempts;
        if (m_failedAttempts >= MAX_ATTEMPTS) {
            m_cooldownSeconds = COOLDOWN_SECS;
            setLoginEnabled(false);
            m_cooldownTimer->start();
            showError(QString("连续登录失败 %1 次，请等待 %2 秒后重试。")
                          .arg(MAX_ATTEMPTS)
                          .arg(m_cooldownSeconds));
        } else {
            showError(QString("账号或密码错误，还剩 %1 次尝试机会。")
                          .arg(MAX_ATTEMPTS - m_failedAttempts));
        }
        m_passwordEdit->clear();
        m_passwordEdit->setFocus();
    }
}

void LoginDialog::onClearClicked()
{
    m_usernameEdit->clear();
    m_passwordEdit->clear();
    clearError();
    m_usernameEdit->setFocus();
}

void LoginDialog::onLoginAttemptCooldown()
{
    --m_cooldownSeconds;
    if (m_cooldownSeconds <= 0) {
        m_cooldownTimer->stop();
        m_failedAttempts = 0;
        setLoginEnabled(true);
        clearError();
    } else {
        showError(QString("账号已被锁定，请等待 %1 秒后重试。").arg(m_cooldownSeconds));
    }
}

void LoginDialog::togglePasswordVisibility(bool checked)
{
    m_passwordEdit->setEchoMode(checked ? QLineEdit::Normal : QLineEdit::Password);
}

bool LoginDialog::validateInput()
{
    if (m_usernameEdit->text().trimmed().isEmpty()) {
        showError("账号不能为空。");
        m_usernameEdit->setFocus();
        return false;
    }
    if (m_passwordEdit->text().isEmpty()) {
        showError("密码不能为空。");
        m_passwordEdit->setFocus();
        return false;
    }
    return true;
}

bool LoginDialog::authenticate(const QString &username, const QString &password)
{
    const QString hash = QCryptographicHash::hash(
        password.toUtf8(), QCryptographicHash::Md5).toHex();
    return (username == ADMIN_USER && hash == ADMIN_PASS_MD5);
}

void LoginDialog::showError(const QString &message)
{
    m_errorLabel->setText(message);
    m_errorLabel->show();
}

void LoginDialog::clearError()
{
    m_errorLabel->clear();
    m_errorLabel->hide();
}

void LoginDialog::setLoginEnabled(bool enabled)
{
    m_loginButton->setEnabled(enabled);
    m_usernameEdit->setEnabled(enabled);
    m_passwordEdit->setEnabled(enabled);
}
