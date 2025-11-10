#include "game.h"

#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    Game FlipflopB;
    FlipflopB.show();
    return app.exec();
}
