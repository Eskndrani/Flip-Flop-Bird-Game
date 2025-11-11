#include "player.h"
#include "block.h"

#include<QPixmap>
#include<QKeyEvent>
#include <qgraphicsscene.h>
#include <qtimer.h>

Player::Player(QGraphicsItem *parent): QObject(), QGraphicsPixmapItem(parent)
{
    mstate=fall1;
    setPixmap(QPixmap(":/Graphics/Graphics/fallBird.png"));
    this->setPos(270,70);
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
    if(x()<=250)
    {
        setPos(250,y()+5);
    }
    setPos(x()-2, y()+5);

}
void Player::flyUp()
{
    setPos(x()+20, y()-50);
    emit flewUp();
    mstate=fly;
}

void Player::ChangeSprite()
{
    if(mstate==fly)
    {
        setPixmap(QPixmap(":/Graphics/Graphics/FlyupBird.png"));
        mstate=flied;
    }
    else if(mstate==fall1 || mstate==flied)
    {
        setPixmap(QPixmap(":/Graphics/Graphics/fallBird.png"));
        mstate=fall2;
    }
    else if(mstate==fall2)
    {
        setPixmap(QPixmap(":/Graphics/Graphics/fallBird2.png"));
        mstate=fall1;
    }

}

void Player::CheckCollision()
{
    QList<QGraphicsItem*> current = collidingItems();
    QSet<QGraphicsItem*> currentSet;
    for (QGraphicsItem* it : std::as_const(current)) {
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

    //     QList<QGraphicsItem*> prev = mColliding.values();
    //     for (QGraphicsItem* oldItem : prev) {
    //         if (!currentSet.contains(oldItem) || oldItem->scene() == nullptr) {
    //             mColliding.remove(oldItem);
    //         }
    //     }
}
void Player::deadth()
{
    emit Died();

    if (CollisionTimer) CollisionTimer->stop();

    if (scene()) scene()->removeItem(this);

    setEnabled(false);
    hide();

    deleteLater();
}
void Player::keyPressEvent(QKeyEvent* event)
{
    if (event->key() == Qt::Key_Space || event->key() == Qt::Key_Up) {
        if (!event->isAutoRepeat()) {
            flyUp();
        }
    }
    if(event->key()== Qt::Key_Control)
    {

    }
    else {
        QGraphicsPixmapItem::keyPressEvent(event);
    }
}
