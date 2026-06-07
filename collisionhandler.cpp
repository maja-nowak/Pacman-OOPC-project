#include "collisionhandler.h"

CollisionHandler::CollisionHandler(Player* player, QList<QGraphicsItem*> ghosts, QObject* parent) 
: QObject(parent), player(player), score(0), ghosts(ghosts), collisionTimer(new QTimer(this)),
catchableTimer(new QTimer(this)) {
    connect(collisionTimer, &QTimer::timeout, this, &CollisionHandler::performCollisionCheck);
    connect(catchableTimer, &QTimer::timeout, this, &CollisionHandler::turnAggressive);
}

int CollisionHandler::getScore() {
    return score;
}

void CollisionHandler::turnAggressive() {
    for (auto item : ghosts) {
        Ghost* ghost = dynamic_cast<Ghost*>(item);
        ghost->setState(Ghost::Aggressive);
    }
}

void CollisionHandler::checkPointCollisions(QGraphicsScene* scene) {
    QList<QGraphicsItem*> items = scene->collidingItems(player);
    for (QGraphicsItem* item : items) {
        Point* point = dynamic_cast<Point*>(item);
        if (point) {
            handlePointCollision(point);
        }
    }
}

void CollisionHandler::checkGhostsCollisions(QGraphicsScene* scene) {
    QList<QGraphicsItem*> items = scene->collidingItems(player);
    for (QGraphicsItem* item : items) {
        if (ghosts.contains(item)) {
            handleGhostCollisions(dynamic_cast<Ghost*>(item));
            break;
        }
    }
}

void CollisionHandler::startCollisionChecks(QGraphicsScene* scene, int intervalMs) {
    collisionTimer->start(intervalMs);
}

void CollisionHandler::handlePointCollision(Point* point) {
    score += point->getValue();
    emit scoreUpdated(score);

    if (point->getValue() == BIGGER_VALUE) {
        catchableTimer->start(CATCHABLE_TIMER);
        emit turnCatchable();
    }

    QGraphicsScene* scene = point->scene();
    if (scene) {
        scene->removeItem(point);
    }
    delete point;
}

void CollisionHandler::handleGhostCollisions(Ghost* ghost) {
    if (ghost->getState() == Ghost::Catchable) {
        score += GHOST_VALUE;
        ghost->setPos(LEFT_GATE_X, GATE_Y + 1);
        ghost->setLocked(true);
    } else {
        collisionTimer->stop();
        emit gameOver(score);
    }
}

void CollisionHandler::performCollisionCheck() {
    QGraphicsScene* scene = player->scene();
    if (scene) {
        checkPointCollisions(scene);
        checkGhostsCollisions(scene);
        checkWin(scene);
    }
}

void CollisionHandler::checkWin(QGraphicsScene* scene) {
    bool pointsRemaining = false;

    for (QGraphicsItem* item : scene->items()) {
        if (dynamic_cast<Point*>(item)) {
            pointsRemaining = true;
            break;
        }
    }

    if (!pointsRemaining) {
        emit win(score);
    }

}
