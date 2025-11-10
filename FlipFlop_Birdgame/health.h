#ifndef HEALTH_H
#define HEALTH_H

#include <QGraphicsTextItem>
#include <QGraphicsItem>

class Health : public QGraphicsTextItem
{
    int mHealth;
public:
    Health(QGraphicsItem* parent = nullptr);
    bool decrease();
    int value() const { return mHealth; }
};

#endif // HEALTH_H
