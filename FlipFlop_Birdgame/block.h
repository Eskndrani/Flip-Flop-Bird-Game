#ifndef BLOCK_H
#define BLOCK_H

#include <QObject>
#include <QGraphicsPixmapItem>
#include <QGraphicsItem>
#include <QGraphicsObject>
#include <QKeyEvent>
#include <QString>
class BLOCK:public QObject ,public QGraphicsPixmapItem
{
    Q_OBJECT
public:
    BLOCK(QGraphicsItem* parent = nullptr, QString type= "");
public slots:
    void approach();
};

#endif // PLAYER_H
