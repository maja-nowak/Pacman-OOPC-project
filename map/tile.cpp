#include "tile.h"
#include "../constants.h"
#include <QPen>
#include <QBrush>

using namespace constants;

Tile::Tile(TileType type, int x, int y, QGraphicsItem* parent)
    : QGraphicsRectItem(parent), type(type){
    setRect(0, 0, TILE_SIZE, TILE_SIZE);
    setPos(x, y);

    switch (type) {
    case TileType::Floor:
    case TileType::Special:
    case TileType::Cage:
        setBrush(QBrush(QColor(FLOOR_COLOR)));
        break;
    case TileType::Wall:
        setBrush(QBrush(QColor(WALL_COLOR)));
        break;
    case TileType::GhostGate:
        setBrush(QBrush(QColor(GATE_COLOR)));
        break;
    }
    setPen(Qt::NoPen);
}
