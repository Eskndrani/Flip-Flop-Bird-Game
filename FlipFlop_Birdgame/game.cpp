#include "game.h"

#include "coin.h"
#include "player.h"
#include <QTimer>
#include <Qbrush>
#include <QGraphicsScene>
#include <QKeyEvent>
#include "block.h"
#include "bestscore.h"
#include <QDebug>
#include <cstdlib>
#include <ctime>

Game::Game(QWidget* parent): QGraphicsView(parent)
{
    myscene= new QGraphicsScene(this);
    this->setScene(myscene);
    
    myscene->setSceneRect(0,0,1080,500);
    myscene->setBackgroundBrush(QBrush(QImage(":/Graphics/Graphics/Background.png")));
    this->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    this->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    this->setFixedSize(1080,500);

    srand(time(nullptr));
   
    QVector<BLOCK*> ground;
    for(int i=0;i<1080/311+1;i++)
    {
        ground <<new BLOCK(nullptr, "Ground");
        ground.back()->setPos(i*(311-10), 500-ground.back()->pixmap().height());
        ground.back()->setZValue(100);
        myscene->addItem(ground.back());
    }
    mPlayer= new Player(nullptr);
    myscene->addItem(mPlayer);
    Health* health = new Health();
    myscene->addItem(health);
    health->setPos(900, 10);
    mPlayer->setHealth(health);
    connect(mPlayer, &Player::Died, this, &Game::gameOver);

    score = new Score();
    myscene->addItem(score);
    score->setPos(10,10);
    connect(mPlayer, &Player::flewUp, score, &Score::increase);

    bestScore = new BestScore();
    myscene->addItem(bestScore);
    bestScore->setPos(200, 10);

    mPlayer->setFlag(QGraphicsItem::ItemIsFocusable);
    mPlayer->setFocus();
    
    QTimer* falltimer= new QTimer(this);
    falltimer->start(50);
    connect(falltimer,&QTimer::timeout,mPlayer,&Player::FallDown);
    QTimer* SpriteChanger= new QTimer(this);
    SpriteChanger->start(100);
    connect(SpriteChanger,&QTimer::timeout,mPlayer,&Player::ChangeSprite);

    QTimer* MakeBlock= new QTimer(this);
    MakeBlock->start(1500);
    connect(MakeBlock,&QTimer::timeout,this,&Game::create_Block);
}

Game::~Game()
{
    
}

void Game::create_Block()
{
    BLOCK* block1= new BLOCK(nullptr, "pipeUp (1)");
    int random_y= rand()%200 +20;
    block1->setPos(1080, random_y-block1->pixmap().height());

    BLOCK* block2= new BLOCK(nullptr, "pipeDown (1)");
    block2->setPos(1080, random_y +150);

    int coin_type=rand()%3;
    int put_coin=rand()%int(std::pow(5,3-coin_type));

    myscene->addItem(block1);
    myscene->addItem(block2);


    QTimer* t1 = new QTimer(block1);
    t1->start(35);
    connect(t1, &QTimer::timeout, block1, &BLOCK::approach);

    QTimer* t2 = new QTimer(block2);
    t2->start(35);
    connect(t2, &QTimer::timeout, block2, &BLOCK::approach);

    if(!put_coin)
    {
        Coin* coin= new Coin(nullptr,coin_type);
        coin->setPos(1080,random_y +50);
        myscene->addItem(coin);
        QTimer* tcoin = new QTimer(coin);
        tcoin->start(35);
        connect(tcoin, &QTimer::timeout, coin, &Coin::approach);
        connect(coin, &Coin::taken, score, &Score::increase);
    }
}

void Game::gameOver()
{
    


    int finalScore = score ? score->getScore() : 0;
    int previousBest = bestScore ? bestScore->getBestScore() : 0;

    if (mPlayer) {
        disconnect(mPlayer, nullptr, this, nullptr);
    }

    if (scene()) {
        const QList<QGraphicsItem*> sceneItems = scene()->items();
        for (QGraphicsItem* it : sceneItems) {
            QObject* obj = dynamic_cast<QObject*>(it);
            if (!obj) continue;
            QList<QTimer*> itemTimers = obj->findChildren<QTimer*>();
            for (QTimer* t : itemTimers) {
                if (t->isActive()) t->stop();
                t->disconnect();
                t->deleteLater();
            }
                    qDebug() << "Game::gameOver() called";
        }
    }

    QList<QTimer*> timers = this->findChildren<QTimer*>();
    for (QTimer* t : timers) {
        if (t->isActive()) t->stop();
        t->disconnect();
        t->deleteLater();
    }

    

    if (bestScore) bestScore->saveBestScore(finalScore);

    if (scene()) scene()->clear();

    if (mPlayer) {
        mPlayer->deleteLater();
        mPlayer = nullptr;
    }

    int displayedBest = std::max(previousBest, finalScore);

    QGraphicsTextItem* gameOverText = new QGraphicsTextItem(
        "Game Over\nYour Score: " + QString::number(finalScore) +
        "\nBest Score: " + QString::number(displayedBest)
    );
    gameOverText->setDefaultTextColor(Qt::red);
                    qDebug() << "Stopped" << timers.size() << "game-owned timers";
    gameOverText->setFont(QFont("times", 50));
    gameOverText->setPos(300, 150);
                    qDebug() << "Saving best score" << finalScore;
                    qDebug() << "Best score saved (now:" << (bestScore ? bestScore->getBestScore() : -1) << ")";
    myscene->addItem(gameOverText);

}
void Game::keyPressEvent(QKeyEvent* event)
{
    QGraphicsView::keyPressEvent(event);
}

