#include "player.h"

#include <QPixmap>
#include <QTransform>

Player::Player(const QString& imagePath, QObject* parent)
    : Character(imagePath, parent), currentlyOpenedPic(false),
    closedPic(":/images/pacman_open"), openedPic(":/images/pacman_closed"),
    queuedDx(0), queuedDy(0) {

    animationTimer = new QTimer(this);
    connect(animationTimer, &QTimer::timeout, this, &Player::animate);

    animationTimer->start(ANIMATION_SPEED);
}

void Player::keyPressEvent(QKeyEvent* event) {
    int step = PLAYER_STEP;
    switch (event->key()) {
    case Qt::Key_Up:
        queuedDx = 0;
        queuedDy = -step;
        break;
    case Qt::Key_Down:
        queuedDx = 0;
        queuedDy = step;
        break;
    case Qt::Key_Right:
        queuedDx = step;
        queuedDy = 0;
        break;
    case Qt::Key_Left:
        queuedDx = -step;
        queuedDy = 0;
        break;
    default:
        break;
    }
}

void Player::setDirection(int dx, int dy) {
    if (!checkDestination(dx, dy)) {
        return;
    }

    Character::setDirection(dx, dy);
    
    if (dx > 0) {
        angle = 0;
    } else if (dx < 0) {
        angle = 180;
    } else if (dy > 0) {
        angle = 90;
    } else if (dy < 0) {
        angle = -90;
    }
}

void Player::tryApplyingQueuedDirection() {
    if (hasQueuedDirection() && checkDestination(queuedDx, queuedDy)) {
        setDirection(queuedDx, queuedDy);
        queuedDx = 0;
        queuedDy = 0;
    }
}

void Player::updatePosition() {
    tryApplyingQueuedDirection();
    Character::updatePosition();
}

void Player::animate() {
    currentlyOpenedPic = !currentlyOpenedPic;

    QString currentPic = currentlyOpenedPic ? openedPic : closedPic;
    QPixmap original = QPixmap(currentPic).scaled(TILE_SIZE, TILE_SIZE);

    QTransform transform;
    transform.rotate(angle);
    QPixmap rotatedPixmap = original.transformed(transform);

    setPixmap(rotatedPixmap);
}

bool Player::checkDestination(int dx, int dy) const {
    return Character::checkDestination(dx, dy);
}

