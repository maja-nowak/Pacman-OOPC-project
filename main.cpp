#include "mainwindow.h"
#include <QApplication>

int main(int argc, char *argv[])
{
    srand(time(0));
    QApplication app(argc, argv);

    MainWindow window;
    window.setWindowTitle("Pac Man");
    window.show();

    return app.exec();
}
