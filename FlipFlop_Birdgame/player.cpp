#include "player.h"
#include "block.h"

#include<QPixmap>
#include<QKeyEvent>
#include <qgraphicsscene.h>
#include <qtimer.h>

Player::Player(QGraphicsItem *parent): QObject(), QGraphicsPixmapItem(parent)
{
    setPixmap(QPixmap(":/Graphics/Graphics/fallBird.png"));
    CollisionTimer = new QTimer(this);
    CollisionTimer->start(1);
    connect(CollisionTimer, &QTimer::timeout, this, &Player::CheckCollision);
}
void Player::FallDown()
{
    if(y()>400)
    {
        return;
    }
    if(x()<=0)
    {
        setPos(0,y()+2);
    }
    setPos(x()-1, y()+2);

}
void Player::flyUp()
{
    setPos(x()+30, y()-50);
    emit flewUp();
}


void Player::CheckCollision()
{
    QList<QGraphicsItem*> current = collidingItems();
    QSet<QGraphicsItem*> currentSet;
    for (QGraphicsItem* it : current) {
        currentSet.insert(it);
    }

    for (QGraphicsItem* item : currentSet) {
        if (typeid(*item) == typeid(BLOCK)) {
            if (!mColliding.contains(item)) {
                if (health && health->decrease()) {
                    deadth();
                    return;
                }
                mColliding.insert(item);
            }
        }
    }

    QList<QGraphicsItem*> prev = mColliding.values();
    for (QGraphicsItem* oldItem : prev) {
        if (!currentSet.contains(oldItem) || oldItem->scene() == nullptr) {
            mColliding.remove(oldItem);
        }
    }
}
void Player::deadth()
{
    // emit the death signal first so connected slots (e.g. Game::gameOver)
    // are invoked while this object is still valid
    emit Died();

    // remove the graphics item from the scene if present, then schedule
    // safe deletion of the QObject part. deleteLater() is safer than
    // delete this because slots triggered by the signal may still be
    // running and deleting 'this' immediately can cause undefined behavior.
    if (scene()) {
        scene()->removeItem(this);
    }
    // schedule deletion of the QObject; the QGraphicsPixmapItem part will
    // be destroyed when the QObject is deleted (multiple inheritance).
    this->deleteLater();
}
void Player::keyPressEvent(QKeyEvent* event)
{
    if (event->key() == Qt::Key_Space || event->key() == Qt::Key_Up) {
        if (!event->isAutoRepeat()) {
            flyUp();
        }
    }
    if(event->key()== Qt::Key_Left)
    {

    }
    else {
        QGraphicsPixmapItem::keyPressEvent(event);
    }
}
