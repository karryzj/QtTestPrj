#include <QApplication>
#include <QFile>
#include "logindialog.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    // Load global stylesheet
    QFile styleFile(":/style.qss");
    if (styleFile.open(QFile::ReadOnly)) {
        app.setStyleSheet(styleFile.readAll());
        styleFile.close();
    }

    LoginDialog loginDlg;
    loginDlg.show();

    return app.exec();
}
