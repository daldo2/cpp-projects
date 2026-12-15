#include <QApplication>
#include "Game.h"

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);
    std::srand(std::time(nullptr));
    Game game;
    game.show();
    return app.exec();
}
