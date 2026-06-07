#include "ghost.h"
#include <iostream>
#include <cstdlib>
#include <set>
#include <QGraphicsScene>

Ghost::Ghost(const QString& imagePath, int step, QObject* parent)
    : Character(imagePath, parent), currentState(Aggressive),
    aggressivePic(imagePath),
    catchablePic(":/images/catchable"), step(step),
    intersectionHandled(false),
    locked(true) {}

void Ghost::setState(State newState){
    currentState = newState;
    switch (newState) {
        case Catchable:
            setPixmap(QPixmap(catchablePic).scaled(TILE_SIZE, TILE_SIZE));
            break;
        default:
            setPixmap(QPixmap(aggressivePic).scaled(TILE_SIZE, TILE_SIZE));
    }
}

Ghost::State Ghost::getState() const
{
    return currentState;
}

bool Ghost::isAtIntersection() const {
    bool canMoveHorizontally = checkDestination(step, 0) || checkDestination(-step, 0);
    bool canMoveVertically = checkDestination(0, step) || checkDestination(0, -step);

    if (dx == 0) {
        return canMoveHorizontally;
    }
    
    if (dy == 0) {
        return canMoveVertically;
    }

    return false;
}

void Ghost::determineDirection() {
    bool validDirection = false;
    int oppositeDx = -dx;
    int oppositeDy = -dy;

    while (!validDirection)
    {
        int newDx = 0, newDy = 0;
        randomizeDirection(newDx, newDy);

        if ((newDx == oppositeDx || newDy == oppositeDy) && isAtIntersection()) {
            continue;
        }
        if (checkDestination(newDx, newDy))
        {
            Character::setDirection(newDx, newDy);
            Character::updatePosition();
            validDirection = true;
            intersectionHandled = true;
        }
    }
}

void Ghost::randomizeDirection(int &dx, int &dy) {
    int randomDirection = rand() % 4;
    switch (randomDirection) {
        case 0:
           dy = -step;
            break;
        case 1:
            dy = step;
            break;
        case 2:
            dx = -step;
            break;
        case 3:
            dx = step;
            break;
        }
}

void Ghost::moveScared() {
    if (!isAtIntersection()) {
        intersectionHandled = false;
    }

    if (!checkDestination(dx, dy) || (!intersectionHandled && isAtIntersection())) {
        determineDirection();
    }
    Character::updatePosition();
}

void Ghost::onTurnCatchable() {
    setState(Catchable);

}

void Ghost::setLocked(bool newState) {
    locked = newState;
}

bool Ghost::getLocked() const {
    return locked;
}

void Ghost::moveOutOfGate() {
    if (pos().x() < LEFT_GATE_X) {
        setDirection(1, 0);
    } else if (pos().x() > RIGHT_GATE_X) {
        setDirection(-1, 0);
    } else if (pos().y() > GATE_Y - TILE_SIZE) {
        setDirection(0, -1);
    } else if (pos().y() <= GATE_Y - TILE_SIZE) {
        setState(Aggressive);
        locked = false;
        return;
    }

    if (checkDestination(dx, dy)) {
        moveBy(dx, dy);
    }
}

void Ghost::updatePosition() {
    if (locked) {
        moveOutOfGate();
    } else if (currentState == Aggressive) {
        moveAggressively();
    } else if (currentState == Catchable) {
        moveScared();
    }
}

bool Ghost::checkDestination(int dx, int dy) const {
    QRectF newRect = this->mapToScene(boundingRect()).boundingRect().translated(dx, dy);
    QList<QGraphicsItem*> itemsAtNewPos = scene()->items(newRect);

    for (QGraphicsItem* item : itemsAtNewPos) {
        if (item == this) {
            continue;
        }

        Tile* tile = dynamic_cast<Tile*>(item);
        if (tile && (tile->getType() == TileType::Wall)) {
            return false;
        } else if (tile && (tile->getType() == TileType::GhostGate)) {
            if (locked) {
                continue;
    }
            return false;
        }
    }

    return true;
}
