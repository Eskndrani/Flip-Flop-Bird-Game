#include "game.h"

#include "player.h"
#include <QTimer>
#include <Qbrush>
#include <QGraphicsScene>
#include <QKeyEvent>
#include "block.h"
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

    mPlayer->setFlag(QGraphicsItem::ItemIsFocusable);
    mPlayer->setFocus();
    
    QTimer* falltimer= new QTimer(this);
    falltimer->start(20);
    connect(falltimer,&QTimer::timeout,mPlayer,&Player::FallDown);

    QTimer* MakeBlock= new QTimer(this);
    MakeBlock->start(1500);
    connect(MakeBlock,&QTimer::timeout,this,&Game::create_Block);
}

Game::~Game()
{
    
}

void Game::create_Block()
{
    BLOCK* block1= new BLOCK(nullptr, "pipeUp");
    int random_y= rand()%200 +50;
    block1->setPos(1080, random_y-block1->pixmap().height());

    BLOCK* block2= new BLOCK(nullptr, "pipeDown");
    block2->setPos(1080, random_y +150);

    myscene->addItem(block1);
    myscene->addItem(block2);

    QTimer* blocktimer= new QTimer(this);
    blocktimer->start(35);
    connect(blocktimer,&QTimer::timeout,block1,&BLOCK::approach);
    connect(blocktimer,&QTimer::timeout,block2,&BLOCK::approach);
}

void Game::gameOver()
{
    myscene->clear();
    QGraphicsTextItem* gameOverText = new QGraphicsTextItem("Game Over");
    gameOverText->setDefaultTextColor(Qt::red);
    gameOverText->setFont(QFont("times", 50));
    gameOverText->setPos(400, 200);
    myscene->addItem(gameOverText);
}
void Game::keyPressEvent(QKeyEvent* event)
{
    QGraphicsView::keyPressEvent(event);
}

