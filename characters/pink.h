#pragma once
#include "ghost.h"

class Pink : public Ghost
{
    Q_OBJECT
public:
    explicit Pink(const QString& imagePath, QObject* parent = nullptr);

protected:
    void moveAggressively() override;
};
