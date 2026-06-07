#include "point.h"

Point::Point(const QString& imagePath, const QPoint& position, QGraphicsItem *parent)
    : QGraphicsPixmapItem(parent), position(position) {
    setPixmap(QPixmap(imagePath).scaled(TILE_SIZE, TILE_SIZE));
    setPos(position.x() * TILE_SIZE, position.y() * TILE_SIZE);
    if (imagePath == SMALLER_POINT_IMG) {
        value = 10;
    }
    else {
        value = 50;
    }
}
