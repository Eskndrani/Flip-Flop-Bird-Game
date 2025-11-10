#ifndef GAME_H
#define GAME_H

#include <QGraphicsView>
#include <QWidget>

#include <QGraphicsScene>
#include "player.h"

class Game : public QGraphicsView
{
    QGraphicsScene* myscene;
    Player* mPlayer;
public:
    Game(QWidget *parent = nullptr);
    ~Game();

};
#endif // GAME_H
