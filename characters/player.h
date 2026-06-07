#pragma once

#include "character.h"
#include <QKeyEvent>
#include <QTimer>

class Player : public Character
{
public:
    explicit Player(const QString& imagePath, QObject* parent = nullptr);

    void keyPressEvent(QKeyEvent* event) override;
    bool checkDestination(int dx, int dy) const override;

protected slots:
    void animate();
    void updatePosition() override;

private:
    QTimer* animationTimer;
    QString const closedPic, openedPic;
    bool currentlyOpenedPic;

    double angle;
    void setDirection(int dx, int dy);

    int queuedDx, queuedDy;
    bool hasQueuedDirection() const {return queuedDx != 0 || queuedDy != 0; }
    void tryApplyingQueuedDirection();
};

