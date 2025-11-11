#include "health.h"
#include <QFont>

Health::Health(QGraphicsItem* parent): QGraphicsTextItem(parent) {
    mHealth = 3;
    setPlainText(QString("Health: " + QString::number(mHealth)));
    setDefaultTextColor(Qt::red);
    setFont(QFont("times", 16));
    setZValue(10);
}

bool Health::decrease()
{
    mHealth--;
    if (mHealth <= 0) {
        setPlainText(QString("Health: " + QString::number(0)));
        return true;
    }
    setPlainText(QString("Health: " + QString::number(mHealth)));
    return false;
}
