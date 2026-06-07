#include "blue.h"

Blue::Blue(const QString& imagePath, Player* player, QObject* parent)
    : Ghost(imagePath, SLOW_GHOST_STEP, parent), player(player)
{
    setDirection(0, 0);
}

void Blue::moveAggressively() {
    int targetDx = 0, targetDy = 0;
    QPointF playerPos = player->pos();
    QPointF ghostPos = pos();

    if (ghostPos.x() < playerPos.x()) {
        targetDx = step;
    } else if (ghostPos.x() > playerPos.x()) {
        targetDx = -step;
    }

    if (ghostPos.y() < playerPos.y()) {
        targetDy = step;
    } else if (ghostPos.y() > playerPos.y()) {
        targetDy = -step;
    }

    if (checkDestination(targetDx, targetDy)) {
        Character::setDirection(targetDx, targetDy);
    }
    else if (checkDestination(targetDx, 0)) {
        Character::setDirection(targetDx, 0);
    }
    else if (checkDestination(0, targetDy)) {
        Character::setDirection(0, targetDy);
    }

    Character::updatePosition();
}
