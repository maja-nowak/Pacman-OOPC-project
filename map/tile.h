#pragma once

#include <QGraphicsRectItem>

enum class TileType {
    Floor,
    Wall,
    GhostGate,
    Special,
    Cage
};

class Tile : public QGraphicsRectItem
{
public:
    explicit Tile(TileType type, int x, int y, QGraphicsItem* parent = nullptr);
    TileType getType() const { return type; }

private:
    TileType type;
};
