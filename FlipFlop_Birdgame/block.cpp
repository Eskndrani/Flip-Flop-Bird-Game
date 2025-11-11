#include "block.h"
#include <QPixmap>
BLOCK::BLOCK(QGraphicsItem* parent, QString type): QGraphicsPixmapItem(parent){
    setPixmap(QPixmap(":/Graphics/Graphics/"+type+".png"));
}

void BLOCK::approach()
{
    setPos(x()-5,y());
    if(x()<=0)
    {
        this->deleteLater();
    }
}
