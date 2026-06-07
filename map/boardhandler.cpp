#include "boardhandler.h"
#include "../constants.h"
#include <QFile>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <stdexcept>

using namespace constants;

BoardHandler::BoardHandler(const QString &filePath) : filePath(filePath) {}

void BoardHandler::loadBoard(QGraphicsScene *scene) {
    QJsonArray jsonLayout = handleJSON();
    layout.clear();

    for (int y = 0; y < jsonLayout.size(); ++y) {
        if (!jsonLayout[y].isArray()) continue;

        QJsonArray row = jsonLayout[y].toArray();
        QVector<int> layoutRow;

        for (int x = 0; x < row.size(); ++x) {
            int tileType = row[x].toInt();
            layoutRow.append(tileType);

            TileType type = determineTileType(tileType);
            Tile *tile = new Tile(type, x * TILE_SIZE, y * TILE_SIZE);
            scene->addItem(tile);
        }

        layout.append(layoutRow);
    }
}

QVector<QVector<int>> BoardHandler::getLayout() const {
    return layout;
}

TileType BoardHandler::determineTileType(int tileType) {
    TileType type;
    switch (tileType) {
    case 0:
        type = TileType::Floor;
        break;
    case 1:
        type = TileType::Wall;
        break;
    case 2:
        type = TileType::GhostGate;
        break;
    case 3:
        type = TileType::Special;
        break;
    case 4:
        type = TileType::Cage;
        break;
    }
    return type;
}

QJsonArray BoardHandler::handleJSON() {
    QFile file(filePath);
    if (!file.open(QIODevice::ReadOnly)) {
        throw std::runtime_error("Failed to open file with board!");
    }

    QByteArray data = file.readAll();
    QJsonDocument doc = QJsonDocument::fromJson(data);
    file.close();

    if (!doc.isObject()) {
        throw std::runtime_error("Invalid JSON structure in code");
    }

    QJsonObject root = doc.object();
    if (!root.contains("layout") || !root["layout"].isArray()) {
        throw std::runtime_error("Missing or invalid layout within file!");
    }

    return root["layout"].toArray();
}
