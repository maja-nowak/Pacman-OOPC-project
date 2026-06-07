#pragma once

#include <QGraphicsScene>
#include <QString>
#include "tile.h"

class BoardHandler
{
public:
    BoardHandler(const QString& filePath);
    void loadBoard(QGraphicsScene *scene);
    
    QVector<QVector<int>> getLayout() const;

private:
    QString filePath;
    QVector<QVector<int>> layout;

    TileType determineTileType(int type);
    QJsonArray handleJSON();
};
