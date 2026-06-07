#pragma once
#include "ghost.h"
#include "../map/boardhandler.h"

class Green : public Ghost
{
    Q_OBJECT
public:
    explicit Green(const QString& imagePath, Player* player, const QVector<QVector<int>> &layout, QObject* parent = nullptr);
    QPoint findPath(int startX, int startY, int targetX, int targetY);

protected:
    void moveAggressively() override;
    Player* player;
    const QVector<QVector<int>> layout; 
};