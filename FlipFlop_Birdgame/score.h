#ifndef SCORE_H
#define SCORE_H
#include <QGraphicsTextItem>
#include <QGraphicsItem>

class Score: public QGraphicsTextItem
{
    int mscore=0;
public:
    Score(QGraphicsItem* parent =nullptr);
    void increase();

};

#endif // SCORE_H
