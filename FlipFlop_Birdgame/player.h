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
    enum Spritestate
    {
        fly ,flied ,fall1 ,fall2
    };
    Spritestate mstate;

    QSet<QGraphicsItem*> mColliding;
public:
    Player(QGraphicsItem* parent = nullptr);
    void setHealth(class Health* h) { health = h; }
public slots:
    void FallDown();
    void flyUp();
    void CheckCollision();
    void deadth();
    void ChangeSprite();
signals:
    void flewUp(int v=1);
    void Died();
protected:
    void keyPressEvent(QKeyEvent* event) override;
};

#endif // PLAYER_H
