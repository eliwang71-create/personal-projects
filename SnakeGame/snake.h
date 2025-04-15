#ifndef SNAKE_H
#define SNAKE_H



#include <QObject>
#include <QList>
#include <QPoint>

class Snake : public QObject
{
    Q_OBJECT
public:
    explicit Snake(QObject *parent = nullptr);

    // 游戏控制
    void startGame();
    void pauseGame();
    void resumeGame();
    void move();

    // 移动方向
    enum Direction { Up, Down, Left, Right };
    void setDirection(Direction newDirection);

    // 获取游戏状态
    QList<QPoint> getBody() const;
    QPoint getFood() const;
    int getScore() const;
    bool isGameOver() const;
    bool isPaused() const;

signals:
    void gameUpdated();  // 游戏状态更新信号
    void gameOver();     // 游戏结束信号


private:
    void generateFood();

    bool checkCollision();

    QList<QPoint> body;
    QPoint food;
    Direction direction;
    int score;
    bool paused;
    bool m_gameOver;
};


#endif // SNAKE_H
