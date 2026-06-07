#include "green.h"
#include <queue>

Green::Green(const QString& imagePath, Player* player, const QVector<QVector<int>> &layout, QObject* parent)
    : Ghost(imagePath, SLOW_GHOST_STEP, parent), layout(layout), player(player)
{
    setDirection(0, 0);
}

void Green::moveAggressively() {
    QPointF playerPos = player->pos();
    QPointF ghostPos = pos();

    int ghostX = static_cast<int>(ghostPos.x() / TILE_SIZE);
    int ghostY = static_cast<int>(ghostPos.y() / TILE_SIZE);
    int playerX = static_cast<int>(playerPos.x() / TILE_SIZE);
    int playerY = static_cast<int>(playerPos.y() / TILE_SIZE);

    QPoint bestMove = findPath(ghostX, ghostY, playerX, playerY);

    if (bestMove != QPoint(-1, -1)) {
        int targetDx = bestMove.x() * step;
        int targetDy = bestMove.y() * step;

        if (checkDestination(targetDx, targetDy)) {
            Character::setDirection(targetDx, targetDy);
        }
    }

    Character::updatePosition();
}

QPoint Green::findPath(int ghostX, int ghostY, int playerX, int playerY) {
    static const QVector<QPoint> directions = {
        {0, -1}, {0, 1}, {-1, 0}, {1, 0}
    };

    struct Node {
        int x;
        int y;
        QPoint direction;
    };

    std::queue<Node> queue;
    QVector<QVector<bool>> visited(layout.size(), QVector<bool>(layout[0].size(), false));
    queue.push({ghostX, ghostY, {0, 0}});
    visited[ghostY][ghostX] = true;

    while (!queue.empty()) {
        Node node = queue.front();
        queue.pop();

        if (node.x == playerX && node.y == playerY) {
            return node.direction;
        }

        for (const QPoint &dir : directions) {
            int newX = node.x + dir.x();
            int newY = node.y + dir.y();

            if (newX >= 0 && newX < layout[0].size() && newY >= 0 && newY < layout.size() &&
                (layout[newY][newX] == static_cast<int>(TileType::Floor) ||
                 layout[newY][newX] == static_cast<int>(TileType::Special)) && !visited[newY][newX]) {
                visited[newY][newX] = true;
                queue.push({newX, newY, node.direction == QPoint(0, 0) ? dir : node.direction});
            }
        }
    }

    return QPoint(-1, -1);
}
