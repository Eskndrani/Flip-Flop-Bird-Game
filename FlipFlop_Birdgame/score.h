#ifndef SCORE_H
#define SCORE_H
#include <QGraphicsTextItem>
#include <QGraphicsItem>

class Score: public QGraphicsTextItem
{
    int mscore=0;
public:
    Score(QGraphicsItem* parent =nullptr);
    void increase(int v=1);
    int getScore();
};

#endif // SCORE_H
