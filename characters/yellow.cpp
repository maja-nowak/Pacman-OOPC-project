#include "yellow.h"
#include <queue>

Yellow::Yellow(const QString& imagePath, Player* player, const QVector<QVector<int>> &layout, QObject* parent)
    : Green(imagePath, player, layout, parent)
{
    setDirection(0, 0);
    targetPoint = QPoint(2, 13);
}

void Yellow::randomizePoint() {
    bool properTile = false;
    int randX, randY;
    while (!properTile) {
        randX = rand() % layout[0].size();
        randY = rand() % layout.size();
        if ((layout[randY][randX] == static_cast<int>(TileType::Floor) 
        || layout[randY][randX] == static_cast<int>(TileType::Special)) 
        && ((qreal) randX != x() / TILE_SIZE && (qreal) randY != y() / TILE_SIZE)) {
            properTile = true;
        }
    }
    targetPoint = QPoint(randX, randY);
}

void Yellow::moveAggressively() {
    QPointF ghostPos = pos();

    int ghostX = static_cast<int>(ghostPos.x() / TILE_SIZE);
    int ghostY = static_cast<int>(ghostPos.y() / TILE_SIZE);
    int targetX = static_cast<int>(targetPoint.x());
    int targetY = static_cast<int>(targetPoint.y());

    if ((ghostY == targetY) && (ghostX == targetX)) {
        randomizePoint();
    }

    QPoint bestMove = findPath(ghostX, ghostY, targetPoint.x(), targetPoint.y());

    if (bestMove != QPoint(-1, -1)) {
        int targetDx = bestMove.x() * step;
        int targetDy = bestMove.y() * step;

        if (checkDestination(targetDx, targetDy)) {
            Character::setDirection(targetDx, targetDy);
        }
    } else {
        throw std::runtime_error("Could not find path to target");
    }

    Character::updatePosition();
}
