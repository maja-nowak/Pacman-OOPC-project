#pragma once

#include <QGraphicsPixmapItem>
#include <QPoint>
#include "../constants.h"

using namespace constants;

class Point : public QGraphicsPixmapItem {
public:
    explicit Point(const QString& imagePath, const QPoint& position, QGraphicsItem *parent = nullptr);

    QPoint getPosition() const {
        return position;
    }

    int getValue() const {
        return value;
    }

private:
    QPoint position;
    int value;
};
