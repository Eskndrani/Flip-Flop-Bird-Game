#ifndef PLAYER_H
#define PLAYER_H

#include <QObject>
#include <QGraphicsPixmapItem>
#include <QGraphicsItem>
#include <QGraphicsObject>
#include <QKeyEvent>
#include "health.h"
#include <QSet>
class Player:public QObject ,public QGraphicsPixmapItem
{
    Q_OBJECT
    Health* health;
    QTimer* CollisionTimer;
    QSet<QGraphicsItem*> mColliding;
public:
    Player(QGraphicsItem* parent = nullptr);
    void setHealth(class Health* h) { health = h; }
public slots:
    void FallDown();
    void flyUp();
    void CheckCollision();
    void deadth();
signals:
    void flewUp();
    void Died();
protected:
    void keyPressEvent(QKeyEvent* event) override;
};

#endif // PLAYER_H
