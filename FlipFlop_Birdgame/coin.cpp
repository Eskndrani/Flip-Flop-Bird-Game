#include "coin.h"
#include "player.h"
#include <cmath>
#include <QString>
#include <QTimer>
Coin::Coin(QGraphicsItem *parent, int type):QGraphicsPixmapItem(parent) {
    setPixmap(QPixmap(QString(":/Graphics/Graphics/Coin")+QString::number(type)+QString(".png")));
    value=std::pow(10,type+1);

    QTimer* TakenChecker= new QTimer(this);
    TakenChecker->start(5);
    connect(TakenChecker,&QTimer::timeout,this, &Coin::CheckTaken);

}

void Coin::CheckTaken()
{
    QList<QGraphicsItem*> colliding_items= collidingItems();
    for(auto it: std::as_const(colliding_items))
    {
        if(typeid(*it)==typeid(Player))
        {
            emit taken(value);
            this->deleteLater();
        }
    }
}

void Coin::approach()
{
    setPos(x()-5,y());
    if(x()<=0)
    {
        this->deleteLater();
    }
}
