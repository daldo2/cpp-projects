#pragma once
#include <QGraphicsView>
#include <QKeyEvent>
#include <QTimer>
#include <vector>
#include "Maze.h"
#include "Player.h"
#include "Collectible.h"
#include "Enemy.h"

class Game : public QGraphicsView {
protected:
    void keyPressEvent(QKeyEvent* event) override;
private:
    QGraphicsScene scene;
    Maze maze;
    Player* player;
    QTimer timer;
    std::vector<Collectible*> collects;
    std::vector<Enemy*> enemies;

    int points = 0;
    QGraphicsTextItem* scoreText;
    QTimer frightenedTimer;
    static const int FRIGHTENED_TIME = 7000;
    static const int CATCH_POINTS = 200;
    int lives = 3;
    QGraphicsTextItem* livesText;
    static const int PLAYER_START_ROW = 1;
    static const int PLAYER_START_COL = 1;
    void setupWindow();
    QGraphicsTextItem* createText(const QString& text, int size, Qt::GlobalColor color);
    void createTexts();
    void createWalls();
    void createPlayer();
    void setupTimers();
    void tick();
    void createCollectibles();
    void collect();
    void updateScore();
    void createEnemies();
    void moveEnemies();
    bool checkCollisions();
    void gameOver();
    void win();
    bool isWin();
    void showEndScreen(const QString& text, Qt::GlobalColor color);
    void startFrightened();
    void endFrightened();
    void catchEnemy(Enemy* enemy);
    void loseLife();
    void resetPositions();
    void updateLives();
public:
    Game();
};
