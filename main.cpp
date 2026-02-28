#include <QApplication>
#include "src/mainwindow.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    
    MainWindow window;
    window.setWindowTitle("Physics Blackboard - 物理教学黑板");
    window.resize(1200, 800);
    window.show();
    
    return app.exec();
}