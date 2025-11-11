#ifndef BESTSCORE_H
#define BESTSCORE_H
#include <QGraphicsTextItem>
#include <QString>
#include <QFont>
#include <QGraphicsTextItem>
#include <QDir>
#include <QStandardPaths>

class BestScore: public QGraphicsTextItem
{
    QString mfilename;
    int mbestscore;
    void loadBestScore();
    QString bestFilePath() const;
public:
    BestScore();
    void saveBestScore(int score);
    int getBestScore();
};

#endif // BESTSCORE_H
