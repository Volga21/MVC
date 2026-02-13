#include "CustomItem.h"

#include <QPainter>

CustomItem::CustomItem()
    :QGraphicsItem()
{
    setFlag(QGraphicsItem::ItemIsMovable);
    setFlag(QGraphicsItem::ItemIsSelectable);
    setFlag(QGraphicsItem::ItemIsFocusable);
}

QRectF CustomItem::boundingRect() const
{
    return QRectF(-50, -50, 100, 100);
}

void CustomItem::paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget)
{
    painter->setBackground(Qt::SolidPattern);
    painter->setPen(Qt::red);
    painter->drawRect(boundingRect());
    painter->drawEllipse(-5, -5, 10, 10);  // Центр в (0,0)
    painter->restore();
    painter->drawLine(0, 5, 0, 10);        // Стрелка вверх
}
