#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QTimer>
#include <QKeyEvent>
#include <QPainter>
#include <QRandomGenerator>
#include <QDialog>
#include <QLabel>
#include <QVBoxLayout>
#include <QPushButton>
#include <QMessageBox>

// 蛇身节点的定义
struct SnakeNode {
    int x;
    int y;
    SnakeNode* next;
    SnakeNode(int _x, int _y) : x(_x), y(_y), next(nullptr) {}
};

// 游戏的状态枚举
enum GameStatus {
    OK = 1, // 正常运行
    ESC,    // 按esc正常退出
    KILL_BY_WALL, // 撞墙
    KILL_BY_SELF  // 撞自己
};

// 蛇行走的方向枚举
enum Direction {
    UP = 1,
    DOWN,
    LEFT,
    RIGHT
};

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

protected:
    void paintEvent(QPaintEvent *event) override;
    void keyPressEvent(QKeyEvent *event) override;

private slots:
    void moveSnake();
    void restartGame();
    void endGame();

private:
    Ui::MainWindow *ui;
    SnakeNode* pSnake;
    SnakeNode* pFood;
    int score;
    int foodWeight;
    int sleepTime;
    GameStatus status;
    Direction dir;
    QTimer* timer;

    void gameStart();
    void welcomeToGame();
    void createMap(QPainter& painter);
    void initSnake();
    void createFood();
    void printHelpInfo(QPainter& painter);
    void snakeMove();
    bool nextIsFood(SnakeNode* pNext);
    void eatFood(SnakeNode* pNext);
    void notEatFood(SnakeNode* pNext);
    void killByWall();
    void killBySelf();
    void gameEnd();
    void freeResources();
};

class WelcomeDialog : public QDialog {
    Q_OBJECT
public:
    WelcomeDialog(QWidget *parent = nullptr);
};

#endif // MAINWINDOW_H



