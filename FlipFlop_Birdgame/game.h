#ifndef GAME_H
#define GAME_H

#include <QGraphicsView>
#include <QWidget>
#include <QKeyEvent>
#include <QGraphicsScene>
#include "player.h"
#include "score.h"
#include "bestscore.h"


class Game : public QGraphicsView
{
    Q_OBJECT
    QGraphicsScene* myscene;
    Player* mPlayer;
    Score* score;
    BestScore* bestScore;
public:
    Game(QWidget *parent = nullptr);
    ~Game();
private slots:
    void create_Block();
    void gameOver();
protected:
    void keyPressEvent(QKeyEvent* event) override;

};
#endif // GAME_H
