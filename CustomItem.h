#ifndef CUSTOMITEM_H
#define CUSTOMITEM_H

#include <QGraphicsItem>

class CustomItem : public QGraphicsItem
{
public:

    CustomItem();

    QRectF	boundingRect() const final;
    void	paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget = nullptr) final;
};

#endif // CUSTOMITEM_H
