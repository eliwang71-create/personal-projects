#include "snake.h"
#include <QRandomGenerator>

Snake::Snake(QObject *parent) : QObject(parent),
    direction(Right), score(0), paused(false), m_gameOver(false)
{
    // 初始化蛇身
    body << QPoint(5,5) << QPoint(4,5) << QPoint(3,5);
    generateFood();
}

void Snake::startGame()
{
    m_gameOver = false;
    score = 0;
    body.clear();
    body << QPoint(5,5) << QPoint(4,5) << QPoint(3,5);
    generateFood();
}

void Snake::generateFood()
{
    do {
        food.setX(QRandomGenerator::global()->bounded(20));
        food.setY(QRandomGenerator::global()->bounded(15));
    } while(body.contains(food));
}

void Snake::move()
{
    if(paused || m_gameOver) return;

    QPoint newHead = body.first();
    switch(direction) {
    case Up:    newHead.ry()--; break;
    case Down:  newHead.ry()++; break;
    case Left:  newHead.rx()--; break;
    case Right: newHead.rx()++; break;
    }

    // 检查碰撞
    if(newHead.x() < 0 || newHead.x() >= 20 ||
       newHead.y() < 0 || newHead.y() >= 15 ||
       body.contains(newHead)) {
        m_gameOver = true;
        emit gameOver();
        return;
    }

    body.prepend(newHead);

    // 吃到食物
    if(newHead == food) {
        score += 10;
        generateFood();
    } else {
        body.removeLast();
    }

    emit gameUpdated();
}
