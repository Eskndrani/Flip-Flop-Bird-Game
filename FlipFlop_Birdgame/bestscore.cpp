#include "bestscore.h"
#include <QFile>
#include <QTextStream>
#include <QDebug>
static QString makeBestFilePath()
{
    QString dir = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
    if (dir.isEmpty()) dir = QDir::homePath();
    QDir d;
    d.mkpath(dir);
    return QDir(dir).filePath(QStringLiteral("Best_Score.txt"));
}

BestScore::BestScore()
{
    mfilename = bestFilePath();
    qDebug()<< mfilename;
    loadBestScore();
    setPlainText(QString("Best Score: " + QString::number(mbestscore)));
    setDefaultTextColor(Qt::blue);
    setZValue(10);
    setFont(QFont("times", 16));
}

QString BestScore::bestFilePath() const
{
    return makeBestFilePath();
}

void BestScore::loadBestScore()
{
    mbestscore = 0;
    QFile f(mfilename);
    if (f.exists() && f.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QTextStream in(&f);
        QString line = in.readLine();
        bool ok = false;
        int v = line.toInt(&ok);
        if (ok) mbestscore = v;
        f.close();
        return;
    }

    QFile res(":/data/Best_Score.txt");
    if (res.exists() && res.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QTextStream in(&res);
        QString line = in.readLine();
        bool ok = false;
        int v = line.toInt(&ok);
        if (ok) mbestscore = v;
        res.close();
    }
}

void BestScore::saveBestScore(int score)
{
    if (score > mbestscore) {
        mbestscore = score;
        QFile f(mfilename);
        if (f.open(QIODevice::WriteOnly | QIODevice::Text | QIODevice::Truncate)) {
            QTextStream out(&f);
            out << QString::number(mbestscore) << '\n';
            f.close();
        }
        setPlainText(QString("Best Score: " + QString::number(mbestscore)));
    }
}

int BestScore::getBestScore()
{
    return mbestscore;
}
