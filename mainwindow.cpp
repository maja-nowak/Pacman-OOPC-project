#include "mainwindow.h"
#include "./ui_mainwindow.h"

#include <QGraphicsView>
#include <stdexcept>
#include <iostream>
#include <QBoxLayout>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    setupViewAndLayout();
    loadBoard();
    setupPlayer();
    setupGhosts();
    setupCollisionHandler();
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::setupViewAndLayout()
{
    QGraphicsScene *scene = new QGraphicsScene(this);
    QGraphicsView *view = new QGraphicsView(scene, this);
    view->setFixedSize(WINDOW_WIDTH, WINDOW_HEIGHT);

    QWidget *container = new QWidget(this);
    QVBoxLayout *boxLayout = new QVBoxLayout(container);

    scoreLabel = new QLabel("Score: 0", this);
    QFont font = scoreLabel->font();
    font.setPointSize(16);
    font.setBold(true);
    scoreLabel->setFont(font);
    boxLayout->addWidget(scoreLabel);

    boxLayout->addWidget(view);
    boxLayout->setContentsMargins(0, 0, 0, 0);
    boxLayout->setSpacing(2);

    setCentralWidget(container);
    this->scene = scene;
}

void MainWindow::loadBoard()
{
    BoardHandler loader(":/map/board.json");
    try {
        loader.loadBoard(scene);
    } catch (const std::runtime_error &e) {
        std::cerr << "Error: " << e.what() << std::endl;
        exit(0);
    }

    layout = loader.getLayout();
    addPoints(scene);
}

void MainWindow::setupPlayer()
{
    player = new Player(":/images/pacman_open.png", this);
    scene->addItem(player);
    player->setPos(TILE_SIZE, TILE_SIZE);
    player->setFlag(QGraphicsItem::ItemIsFocusable);
    player->setFocus();
}

void MainWindow::setupGhosts()
{
    pink = new Pink(":/images/pink.png", this);
    scene->addItem(pink);
    pink->setPos(LEFT_GATE_X + TILE_SIZE, GATE_Y + TILE_SIZE);
    ghosts.append(pink);

    blue = new Blue(":/images/blue.png", player, this);
    scene->addItem(blue);
    blue->setPos(LEFT_GATE_X - TILE_SIZE, GATE_Y + TILE_SIZE);
    ghosts.append(blue);

    green = new Green(":/images/green.png", player, layout, this);
    scene->addItem(green);
    green->setPos(LEFT_GATE_X + 2 * TILE_SIZE, GATE_Y + TILE_SIZE);
    ghosts.append(green);

    yellow = new Yellow(":/images/yellow.png", player, layout, this);
    scene->addItem(yellow);
    yellow->setPos(LEFT_GATE_X + TILE_SIZE, GATE_Y + TILE_SIZE);
    ghosts.append(yellow);
}

void MainWindow::setupCollisionHandler()
{
    collisionHandler = new CollisionHandler(player, ghosts, this);
    connect(collisionHandler, &CollisionHandler::scoreUpdated, this, &MainWindow::updateScore);
    collisionHandler->startCollisionChecks(scene, COLLISION_CHECK_TIMER);

    connect(collisionHandler, &CollisionHandler::gameOver, this, &MainWindow::onGameOver);
    connect(collisionHandler, &CollisionHandler::win, this, &MainWindow::onWin);
    connect(collisionHandler, &CollisionHandler::turnCatchable, pink, &Ghost::onTurnCatchable);
    connect(collisionHandler, &CollisionHandler::turnCatchable, blue, &Ghost::onTurnCatchable);
    connect(collisionHandler, &CollisionHandler::turnCatchable, green, &Ghost::onTurnCatchable);
    connect(collisionHandler, &CollisionHandler::turnCatchable, yellow, &Ghost::onTurnCatchable);
}

void MainWindow::onGameOver(int finalScore) {
    QGraphicsScene* gameOverScene = new QGraphicsScene(this);

    QGraphicsTextItem* gameOverText = new QGraphicsTextItem(
        QString("Game Over!\nYour Score: %1").arg(finalScore)
    );
    QFont font("Arial", 32, QFont::Bold);
    gameOverText->setFont(font);
    gameOverText->setDefaultTextColor(Qt::red);
    gameOverText->setPos(WINDOW_WIDTH / 4, WINDOW_HEIGHT / 3);
    gameOverScene->addItem(gameOverText);

    QGraphicsView* view = findChild<QGraphicsView*>();
    if (view) {
        view->setScene(gameOverScene);
    }
}

void MainWindow::onWin(int finalScore) {
    QGraphicsScene* winScene = new QGraphicsScene(this);

    QGraphicsTextItem* winText = new QGraphicsTextItem(
        QString("You won!\nYour Score: %1").arg(finalScore)
    );
    QFont font("Arial", 32, QFont::Bold);
    winText->setFont(font);
    winText->setDefaultTextColor(Qt::blue);
    winText->setPos(WINDOW_WIDTH / 4, WINDOW_HEIGHT / 3);
    winScene->addItem(winText);

    QGraphicsView* view = findChild<QGraphicsView*>();
    if (view) {
        view->setScene(winScene);
    }
}

void MainWindow::addPoints(QGraphicsScene *scene) {
    for (int row = 0; row < layout.size(); ++row) {
        for (int col = 0; col < layout[row].size(); ++col) {
            if (layout[row][col] == 0) {
                QPoint position(col, row);
                Point *point = new Point(SMALLER_POINT_IMG, position);
                point->setPos(col * TILE_SIZE, row * TILE_SIZE);
                scene->addItem(point);
            }
            else if (layout[row][col] == 3) {
                QPoint position(col, row);
                Point *point = new Point(BIGGER_POINT_IMG, position);
                point->setPos(col * TILE_SIZE, row * TILE_SIZE);
                scene->addItem(point);
            }
        }
    }
}

void MainWindow::updateScore(int newScore) {
    scoreLabel->setText(QString("Score: %1").arg(newScore));
}
