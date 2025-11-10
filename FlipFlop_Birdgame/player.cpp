#include "player.h"

#include<QPixmap>
Player::Player(QGraphicsItem *parent): QObject(), QGraphicsPixmapItem(parent)
{
    setPixmap(QPixmap(":/Graphics/Graphics/Bird.png"));
}
