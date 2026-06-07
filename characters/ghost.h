#pragma once

#include "character.h"
#include "player.h"

class Ghost : public Character
{
public:
    enum State {
        Aggressive,
        Catchable
    };
    explicit Ghost(const QString& imagePath, int step, QObject* parent = nullptr);

    void setState(State newState);
    State getState() const;

    void setLocked(bool newState);
    bool getLocked() const;

public slots:
    void onTurnCatchable();

protected slots:
    void updatePosition() override;

protected:
    State currentState;
    QString const aggressivePic, catchablePic;
    bool intersectionHandled;
    int step;
    bool locked;

    virtual bool checkDestination(int dx, int dy) const override;
    bool isAtIntersection() const;
    void randomizeDirection(int &dx, int &dy);
    void determineDirection();

    virtual void moveAggressively() = 0;
    void moveOutOfGate();
    void moveScared();
};
