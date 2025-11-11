#ifndef COIN_H
#define COIN_H

#include <QGraphicsPathItem>
#include <QObject>
#include <QGraphicsItem>

class Coin: public QObject ,public QGraphicsPixmapItem
{
    Q_OBJECT
    int value;
public:
    Coin(QGraphicsItem* parent, int type);
signals:
    void taken(int v);
public slots:
    void CheckTaken();
    void approach();
};

#endif // COIN_H
