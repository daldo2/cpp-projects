#include "Game.h"
#include "SimpleCollectible.h"
#include "SpecialCollectible.h"
#include "Enemies.h"

Game::Game() {
    setupWindow();
    createTexts();
    createWalls();
    createCollectibles();
    createEnemies();
    createPlayer();
    setupTimers();
}

void Game::setupWindow() {
    setBackgroundBrush(Qt::black);
    setScene(&scene);
    setFixedSize(maze.getCols() * Maze::TILE + Maze::TILE + 5, maze.getRows() * Maze::TILE + Maze::TILE * 4);
}

QGraphicsTextItem* Game::createText(const QString& text, int size, Qt::GlobalColor color) {
    QGraphicsTextItem* item = scene.addText(text);
    item->setDefaultTextColor(color);
    item->setFont(QFont("Arial", size));
    return item;
}

void Game::createTexts() {
    scoreText = createText("Score: 0", 20, Qt::white);
    scoreText->setPos(0, -Maze::TILE);
    livesText = createText("", 20, Qt::white);
    updateLives();
}

void Game::createWalls() {
    for (int i = 0; i < maze.getRows(); i++) {
        for (int j = 0; j < maze.getCols(); j++) {
            if (maze.isWall(i,j)) {
                int x = Maze::TILE * j;
                int y = Maze::TILE * i;
                scene.addRect(x, y, Maze::TILE, Maze::TILE, QPen(Qt::NoPen), QBrush(Qt::darkCyan));
            }
        }
    }
}

void Game::createPlayer() {
    player = new Player(PLAYER_START_ROW, PLAYER_START_COL);
    scene.addItem(player);
    collect();
}

void Game::setupTimers() {
    connect(&timer, &QTimer::timeout, this, &Game::tick);
    frightenedTimer.setSingleShot(true);
    connect(&frightenedTimer, &QTimer::timeout, this, &Game::endFrightened);
    timer.start(200);
}

void Game::createCollectibles() {
    for (int i = 0; i < maze.getRows(); i++) {
        for (int j = 0; j < maze.getCols(); j++) {
            if (maze.getTile(i,j) == '.') {
                SimpleCollectible *simple = new SimpleCollectible(i,j);
                collects.push_back(simple);
                scene.addItem(simple);
            }
            if (maze.getTile(i,j) == 'o') {
                SpecialCollectible *special = new SpecialCollectible(i,j);
                collects.push_back(special);
                scene.addItem(special);
            }
        }
    }
}

void Game::collect() {
    int row = player->getRow();
    int col = player->getCol();
    for (int i = 0; i < (int)collects.size(); i++) {
        if (collects[i]->getRow() == row && collects[i]->getCol() == col) {
            points += collects[i]->getPoints();
            if (collects[i]->isSpecial()) {
                startFrightened();
            }
            scene.removeItem(collects[i]);
            delete collects[i];
            collects.erase(collects.begin() + i);
            break;
        }
    }
}

void Game::updateScore() {
    scoreText->setPlainText("Score: " + QString::number(points));
}

void Game::createEnemies() {
    for (int i = 0; i < maze.getRows(); i++) {
        for (int j = 0; j < maze.getCols(); j++) {
            Enemy *enemy = nullptr;
            if (maze.getTile(i,j) == 'r') {
                enemy = new RandomEnemy(i,j);
            }
            if (maze.getTile(i,j) == 'c') {
                enemy = new ChaserEnemy(i,j);
            }
            if (maze.getTile(i,j) == 'n') {
                enemy = new RunnerEnemy(i,j);
            }
            if (maze.getTile(i,j) == 'g') {
                enemy = new GuardEnemy(i,j, 10, 19, 1, 10);
            }
            if (enemy != nullptr) {
                enemies.push_back(enemy);
                scene.addItem(enemy);
            }
        }
    }
}

void Game::moveEnemies() {
    for (int i = 0; i < (int)enemies.size(); i++) {
        enemies[i]->move(maze, *player);
    }
}

bool Game::checkCollisions() {
    for (int i = 0; i < (int)enemies.size(); i++) {
        if (enemies[i]->getCol() == player->getCol() && enemies[i]->getRow() == player->getRow() ){
            if (enemies[i]->isFrightened()) {
                catchEnemy(enemies[i]);
            }
            else {
                return true;
            }
        }
    }
    return false;
}

void Game::tick() {
    player->turn(maze);
    player->step(maze);
    collect();
    if (checkCollisions()) {
        loseLife();
        return;
    }
    moveEnemies();
    updateScore();
    if (checkCollisions()) {
        loseLife();
        return;
    }
    if (isWin()) {
        win();
    }
}

bool Game::isWin() {
    return collects.empty();
}

void Game::keyPressEvent(QKeyEvent *event) {
    if (event->key() == Qt::Key_W || event->key() == Qt::Key_Up) {
        player->setNextDirection(-1, 0);
    }
    if (event->key() == Qt::Key_S || event->key() == Qt::Key_Down) {
        player->setNextDirection(1, 0);
    }
    if (event->key() == Qt::Key_D || event->key() == Qt::Key_Right) {
        player->setNextDirection(0, 1);
    }
    if (event->key() == Qt::Key_A || event->key() == Qt::Key_Left) {
        player->setNextDirection(0, -1);
    }
}

void Game::gameOver() {
    showEndScreen("GAME OVER", Qt::red);
}

void Game::win() {
    showEndScreen("YOU WIN", Qt::green);
}

void Game::showEndScreen(const QString& text, Qt::GlobalColor color) {
    timer.stop();
    frightenedTimer.stop();

    int width = maze.getCols() * Maze::TILE;
    int height = maze.getRows() * Maze::TILE;

    QGraphicsRectItem* shade = scene.addRect(0, 0, width, height, QPen(Qt::NoPen), QBrush(Qt::black));
    shade->setOpacity(0.7);
    shade->setZValue(1);

    QGraphicsTextItem* title = createText(text, 48, color);
    title->setFont(QFont("Arial", 48, QFont::Bold));
    title->setZValue(2);
    title->setPos((width - title->boundingRect().width()) / 2, height / 2 - title->boundingRect().height());

    QGraphicsTextItem* finalScore = createText("Score: " + QString::number(points), 24, Qt::white);
    finalScore->setZValue(2);
    finalScore->setPos((width - finalScore->boundingRect().width()) / 2, height / 2 + 10);
}

void Game::startFrightened() {
    for (int i = 0; i < (int)enemies.size(); i++) {
        enemies[i]->setFrightened(true);
    }
    frightenedTimer.start(FRIGHTENED_TIME);
}

void Game::endFrightened() {
    for (int i = 0; i < (int)enemies.size(); i++) {
        enemies[i]->setFrightened(false);
    }
}

void Game::catchEnemy(Enemy* enemy) {
    points += CATCH_POINTS;
    enemy->respawn();
}

void Game::loseLife() {
    lives--;
    updateLives();
    if (lives == 0) {
        gameOver();
        return;
    }
    resetPositions();
}

void Game::resetPositions() {
    frightenedTimer.stop();
    endFrightened();
    player->moveTo(PLAYER_START_ROW, PLAYER_START_COL);
    player->setDirection(0, 0);
    player->setNextDirection(0, 0);
    for (int i = 0; i < (int)enemies.size(); i++) {
        enemies[i]->respawn();
    }
}

void Game::updateLives() {
    livesText->setPlainText("Lives: " + QString::number(lives));
    int width = maze.getCols() * Maze::TILE;
    livesText->setPos(width - livesText->boundingRect().width(), -Maze::TILE);
}
