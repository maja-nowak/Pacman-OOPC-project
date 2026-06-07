#pragma once

#include "../constants.h"
#include "../map/tile.h"
#include <QObject>
#include <QGraphicsPixmapItem>

using namespace constants;

class Character : public QObject, public QGraphicsPixmapItem
{
    Q_OBJECT
public:
    explicit Character(const QString& imagePath, QObject *parent = nullptr);
    void setDirection(int dx, int dy);
    int getDx();
    int getDy();

protected slots:
    virtual void updatePosition();

protected:
    int dx, dy;
    QTimer* moveTimer;

    virtual bool checkDestination(int dx, int dy) const;
};
