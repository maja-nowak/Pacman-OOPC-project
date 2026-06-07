#pragma once

#include "characters/ghost.h"
#include "map/point.h"
#include <QGraphicsScene>

class CollisionHandler : public QObject {
    Q_OBJECT

public:
    explicit CollisionHandler(Player* player, QList<QGraphicsItem*> ghosts, QObject* parent = nullptr);
    void checkPointCollisions(QGraphicsScene* scene);
    void checkGhostsCollisions(QGraphicsScene* scene);

    int getScore();
    void startCollisionChecks(QGraphicsScene* scene, int intervalMs);

private:
    int score;
    Player* player;
    QList<QGraphicsItem*> ghosts;
    QTimer* collisionTimer;
    QTimer* catchableTimer;

    void handlePointCollision(Point* point);
    void handleGhostCollisions(Ghost* ghost);
    void checkWin(QGraphicsScene* scene);

private slots:
    void performCollisionCheck();
    void turnAggressive();

signals:
    void scoreUpdated(int newScore);
    void gameOver(int finalScore);
    void turnCatchable();
    void win(int finalScore);
};
