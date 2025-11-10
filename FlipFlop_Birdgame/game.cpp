#include "game.h"

#include <QGraphicsScene>

Game::Game(QWidget* parent): QGraphicsView(parent)
{
    myscene= new QGraphicsScene(this);
    this->setScene(myscene);

    mPlayer= new Player(nullptr);
    myscene->addItem(mPlayer);

}
Game::~Game()
{

}

