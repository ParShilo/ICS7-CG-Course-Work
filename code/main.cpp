#include <QApplication>
#include <string>
#include <thread>
#include "ui/MainWindow.hpp"

int main(int argc, char* argv[])
{
    QApplication app(argc, argv);

    unsigned int threads = std::thread::hardware_concurrency();
    
    for (int i = 1; i < argc; ++i)
        if (std::string(argv[i]) == "--single")
            threads = 1;

    MainWindow window(threads);
    window.show();

    return app.exec();
}