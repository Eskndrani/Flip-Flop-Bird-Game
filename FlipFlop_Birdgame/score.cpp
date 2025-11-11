#include "score.h"
#include "QString"
#include <QFont>
Score::Score(QGraphicsItem* parent):QGraphicsTextItem(parent) {

    mscore=0;

    setPlainText(QString("Score:" + QString::number(mscore)));
    setDefaultTextColor(Qt::black);
    setFont(QFont("times",16));
    setZValue(10);
}

void Score::increase(int v)
{
    mscore+=v;
    setPlainText(QString("Score:" + QString::number(mscore)));
}

int Score::getScore()
{
    return mscore;
}
