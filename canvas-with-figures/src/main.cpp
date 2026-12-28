#include "MainWindow.h"
#include "StyleLoader.h"

#include <QApplication>

int main(int argc, char* argv[])
{
    QApplication application(argc, argv);
    StyleLoader::apply(application);

    MainWindow window;
    window.show();
    return application.exec();
}
