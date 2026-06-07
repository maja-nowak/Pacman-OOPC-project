#include "pink.h"

Pink::Pink(const QString& imagePath, QObject* parent)
    : Ghost(imagePath, FAST_GHOST_STEP, parent)
{
    setDirection(0, 0);
}

void Pink::moveAggressively() {
    moveScared();
}
