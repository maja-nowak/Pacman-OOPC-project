#include "character.h"
#include <QPixmap>
#include <QGraphicsScene>
#include <QGraphicsItem>
#include <QTimer>

Character::Character(const QString& imagePath, QObject *parent)
    : QObject(parent), QGraphicsPixmapItem(),
    dx(0), dy(0) {
    setPixmap(QPixmap(imagePath).scaled(TILE_SIZE, TILE_SIZE));

    moveTimer = new QTimer(this);
    connect(moveTimer, &QTimer::timeout, this, &Character::updatePosition);
    moveTimer->start(MOVING_TIMER);
}

void Character::setDirection(int dx, int dy) {
    this->dx = dx;
    this->dy = dy;
}

int Character::getDx() {
    return dx;
}

int Character::getDy() {
    return dy;
}

void Character::updatePosition() {
    if (checkDestination(dx, dy)) {
        moveBy(dx, dy);
    }
}

bool Character::checkDestination(int dx, int dy) const {
    QRectF newRect = this->mapToScene(boundingRect()).boundingRect().translated(dx, dy);
    QList<QGraphicsItem*> itemsAtNewPos = scene()->items(newRect);

    for (QGraphicsItem* item : itemsAtNewPos) {
        if (item == this) {
            continue;
        }

        Tile* tile = dynamic_cast<Tile*>(item);
        if (tile && (tile->getType() == TileType::Wall || tile->getType() == TileType::GhostGate)) {
            return false;
        }
    }

    return true;
}
