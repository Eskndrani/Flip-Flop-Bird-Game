#include "score.h"
#include "QString"
#include <QFont>
Score::Score(QGraphicsItem* parent):QGraphicsTextItem(parent) {

    mscore=0;

    setPlainText(QString("Score:" + QString::number(mscore)));
    setDefaultTextColor(Qt::black);
    setFont(QFont("times",16));
}

void Score::increase()
{
    mscore++;
    setPlainText(QString("Score:" + QString::number(mscore)));
}
