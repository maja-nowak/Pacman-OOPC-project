#pragma once
#include "green.h"

class Yellow : public Green
{
    Q_OBJECT
public:
    explicit Yellow(const QString& imagePath, Player* player, const QVector<QVector<int>> &layout, QObject* parent = nullptr);

protected:
    void moveAggressively() override;
    QPoint targetPoint;
    
    void randomizePoint();
};