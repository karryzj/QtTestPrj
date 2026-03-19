#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QLabel>
#include <QPushButton>

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(const QString &username, QWidget *parent = nullptr);
    ~MainWindow() = default;

private slots:
    void onLogoutClicked();

private:
    void setupUI(const QString &username);

    QLabel      *m_welcomeLabel;
    QPushButton *m_logoutButton;
};

#endif // MAINWINDOW_H
