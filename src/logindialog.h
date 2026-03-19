#ifndef LOGINDIALOG_H
#define LOGINDIALOG_H

#include <QDialog>
#include <QLineEdit>
#include <QPushButton>
#include <QLabel>
#include <QCheckBox>
#include <QTimer>

class LoginDialog : public QDialog
{
    Q_OBJECT

public:
    explicit LoginDialog(QWidget *parent = nullptr);
    ~LoginDialog() = default;

private slots:
    void onLoginClicked();
    void onClearClicked();
    void onLoginAttemptCooldown();
    void togglePasswordVisibility(bool checked);

private:
    void setupUI();
    void setupConnections();
    bool validateInput();
    bool authenticate(const QString &username, const QString &password);
    void showError(const QString &message);
    void clearError();
    void setLoginEnabled(bool enabled);

    QLabel      *m_titleLabel;
    QLabel      *m_usernameLabel;
    QLabel      *m_passwordLabel;
    QLabel      *m_errorLabel;
    QLineEdit   *m_usernameEdit;
    QLineEdit   *m_passwordEdit;
    QCheckBox   *m_showPasswordCheck;
    QCheckBox   *m_rememberMeCheck;
    QPushButton *m_loginButton;
    QPushButton *m_clearButton;

    int     m_failedAttempts;
    QTimer *m_cooldownTimer;
    int     m_cooldownSeconds;

    static constexpr int MAX_ATTEMPTS    = 3;
    static constexpr int COOLDOWN_SECS   = 30;
};

#endif // LOGINDIALOG_H
