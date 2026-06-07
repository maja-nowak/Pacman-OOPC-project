#pragma once
#include "ghost.h"

class Blue : public Ghost
{
    Q_OBJECT
public:
    explicit Blue(const QString& imagePath, Player* player, QObject* parent = nullptr);

protected:
    void moveAggressively() override;
    Player* player;
};
