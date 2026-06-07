#pragma once

#include <QMainWindow>
#include <QLabel>
#include <QGraphicsTextItem>

#include "characters/pink.h"
#include "characters/blue.h"
#include "characters/green.h"
#include "characters/yellow.h"
#include "collisionhandler.h"

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();
    void addPoints(QGraphicsScene *scene);

private:
    Ui::MainWindow *ui;
    QGraphicsScene *scene;
    QGraphicsView *view;
    
    QVector<QVector<int>> layout; 
    
    Player *player;
    Pink* pink;
    Blue* blue;
    Green* green;
    Yellow* yellow;
    QList<QGraphicsItem*> ghosts;
    
    CollisionHandler* collisionHandler;

    QLabel *scoreLabel;

    void setupViewAndLayout();
    void loadBoard();
    void setupPlayer();
    void setupGhosts();
    void setupCollisionHandler();

private slots:
    void updateScore(int newScore);
    void onGameOver(int finalScore);
    void onWin(int finalScore);
};
