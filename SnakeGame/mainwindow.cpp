#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QMessageBox>
#include <QPushButton>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    setWindowTitle("贪吃蛇小游戏");
    setFixedSize(600, 800); // 设置固定窗口大小
    gameStart();
    timer = new QTimer(this);
    connect(timer, &QTimer::timeout, this, &MainWindow::moveSnake);
    timer->start(sleepTime);
}

MainWindow::~MainWindow()
{
    delete ui;
    gameEnd();
}

void MainWindow::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event);
    QPainter painter(this);
    painter.fillRect(rect(), Qt::white); // 设置背景色为白色

    // 绘制地图
    createMap(painter);

    // 绘制蛇
    SnakeNode* cur = pSnake;
    while (cur) {
        painter.setBrush(Qt::darkGreen);
        painter.drawEllipse(cur->x * 20, cur->y * 20 + 40, 20, 20);
        cur = cur->next;
    }

    // 绘制食物
    if (pFood) {
        painter.setBrush(Qt::red);
        painter.drawEllipse(pFood->x * 20, pFood->y * 20 + 40, 20, 20);
    }

    // 在窗口下方绘制信息和提示
    printHelpInfo(painter);
}

void MainWindow::keyPressEvent(QKeyEvent *event)
{
    switch (event->key()) {
    case Qt::Key_Up:
        if (dir != DOWN) dir = UP;
        break;
    case Qt::Key_Down:
        if (dir != UP) dir = DOWN;
        break;
    case Qt::Key_Left:
        if (dir != RIGHT) dir = LEFT;
        break;
    case Qt::Key_Right:
        if (dir != LEFT) dir = RIGHT;
        break;
    case Qt::Key_Escape:
        status = ESC;
        timer->stop();
        gameEnd();
        break;
    case Qt::Key_Space:
        if (timer->isActive()) {
            timer->stop();
        } else {
            timer->start(sleepTime);
        }
        break;
    case Qt::Key_F3:
        if (sleepTime >= 80) {
            sleepTime -= 30;
            foodWeight += 2;
            timer->setInterval(sleepTime);
        }
        break;
    case Qt::Key_F4:
        if (foodWeight > 2) {
            sleepTime += 30;
            foodWeight -= 2;
            timer->setInterval(sleepTime);
        }
        break;
    }
}

void MainWindow::moveSnake()
{
    if (status == OK) {
        snakeMove();
        update();
    }
}

void MainWindow::gameStart()
{
    welcomeToGame();
    initSnake();
    createFood();
    score = 0;
    foodWeight = 10;
    sleepTime = 200;
    status = OK;
    dir = RIGHT;
}

void MainWindow::welcomeToGame()
{
    WelcomeDialog dialog(this);
    dialog.exec();
}

void MainWindow::createMap(QPainter& painter)
{
    // 绘制墙体
    QPen pen(Qt::black, 3);
    painter.setPen(pen);

    // 上墙体
    painter.drawLine(0, 40, 600, 40);

    // 下墙体
    painter.drawLine(0, 600, 600, 600);

    // 左墙体
    painter.drawLine(0, 40, 0, 600);

    // 右墙体
    painter.drawLine(600, 40, 600, 600);
}

void MainWindow::initSnake()
{
    // 创建5个蛇身的节点
    for (int i = 0; i < 5; i++) {
        SnakeNode* cur = new SnakeNode(12 + i, 15);
        if (pSnake == nullptr) {
            pSnake = cur;
        } else {
            cur->next = pSnake;
            pSnake = cur;
        }
    }
}

void MainWindow::createFood()
{
    int x, y;
    do {
        x = QRandomGenerator::global()->bounded(1, 29);
        y = QRandomGenerator::global()->bounded(1, 29);
    } while (x % 2 != 0);

    // 检查食物是否在蛇身上
    SnakeNode* cur = pSnake;
    while (cur) {
        if (x == cur->x && y == cur->y) {
            createFood();
            return;
        }
        cur = cur->next;
    }

    if (pFood) {
        delete pFood;
    }
    pFood = new SnakeNode(x, y);
}

void MainWindow::printHelpInfo(QPainter& painter)
{
    QFont font("Arial", 14);
    painter.setFont(font);
    painter.setPen(Qt::blue);

    painter.drawText(20, 620, QString("总分: %1").arg(score));
    painter.drawText(20, 650, QString("食物分值: %1").arg(foodWeight));
    painter.drawText(20, 680, "不能穿墙，不能咬到自己");
    painter.drawText(20, 710, "用↑ ↓ ← →来控制蛇的移动");
    painter.drawText(300, 680, "F3是加速，F4是减速");
    painter.drawText(300, 710, "ESC退出 SPACE暂停");
}

void MainWindow::snakeMove()
{
    SnakeNode* pNext = new SnakeNode(0, 0);
    switch (dir) {
    case UP:
        pNext->x = pSnake->x;
        pNext->y = pSnake->y - 1;
        break;
    case DOWN:
        pNext->x = pSnake->x;
        pNext->y = pSnake->y + 1;
        break;
    case LEFT:
        pNext->x = pSnake->x - 1;
        pNext->y = pSnake->y;
        break;
    case RIGHT:
        pNext->x = pSnake->x + 1;
        pNext->y = pSnake->y;
        break;
    }

    // 下一个坐标是否是食物
    if (nextIsFood(pNext)) {
        // 是食物就吃掉
        eatFood(pNext);
    } else {
        // 不是食物就走一步
        notEatFood(pNext);
    }
    // 检测撞墙
    killByWall();
    // 检测撞自己
    killBySelf();
}

bool MainWindow::nextIsFood(SnakeNode* pNext)
{
    return pFood && pFood->x == pNext->x && pFood->y == pNext->y;
}

void MainWindow::eatFood(SnakeNode* pNext)
{
    pNext->next = pSnake;
    pSnake = pNext;
    score += foodWeight;
    createFood();
}

void MainWindow::notEatFood(SnakeNode* pNext)
{
    pNext->next = pSnake;
    pSnake = pNext;
    // 释放尾节点
    SnakeNode* cur = pSnake;
    while (cur->next->next) {
        cur = cur->next;
    }
    delete cur->next;
    cur->next = nullptr;
}

void MainWindow::killByWall()
{
    if (pSnake->x <= 0 || pSnake->x >= 29 || pSnake->y <= 0 || pSnake->y >= 27) {
        status = KILL_BY_WALL;
        timer->stop();
        gameEnd();
    }
}

void MainWindow::killBySelf()
{
    SnakeNode* cur = pSnake->next;
    while (cur) {
        if (cur->x == pSnake->x && cur->y == pSnake->y) {
            status = KILL_BY_SELF;
            timer->stop();
            gameEnd();
            return;
        }
        cur = cur->next;
    }
}

void MainWindow::gameEnd()
{
    QString message;
    switch (status) {
    case ESC:
        message = "不玩算了";
        break;
    case KILL_BY_WALL:
        message = "你撞墙而亡，游戏结束";
        break;
    case KILL_BY_SELF:
        message = "你吃掉了你自己，游戏结束";
        break;
    }

    QMessageBox msgBox;
    msgBox.setWindowTitle("游戏结束");
    msgBox.setText(message);
    msgBox.setIcon(QMessageBox::Information);
    QPushButton *restartButton = msgBox.addButton("重新开始", QMessageBox::AcceptRole);
    QPushButton *endButton = msgBox.addButton("结束游戏", QMessageBox::RejectRole);
    msgBox.setDefaultButton(restartButton);
    msgBox.exec();

    if (msgBox.clickedButton() == restartButton) {
        restartGame();
    } else if (msgBox.clickedButton() == endButton) {
        endGame();
    }
}

void MainWindow::restartGame()
{
    freeResources(); // 释放资源
    gameStart();     // 重新开始游戏
    timer->start(sleepTime);
}

void MainWindow::endGame()
{
    close(); // 关闭游戏窗口
}

void MainWindow::freeResources()
{
    // 释放链表资源
    while (pSnake) {
        SnakeNode* del = pSnake;
        pSnake = pSnake->next;
        delete del;
    }
    if (pFood) {
        delete pFood;
        pFood = nullptr;
    }
}

WelcomeDialog::WelcomeDialog(QWidget *parent) : QDialog(parent) {
    setWindowTitle("欢迎来到贪吃蛇游戏");
    setFixedSize(300, 250);

    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->setContentsMargins(20, 20, 20, 20); // 设置边距

    QLabel *titleLabel = new QLabel("欢迎来到贪吃蛇游戏！", this);
    titleLabel->setAlignment(Qt::AlignCenter);
    titleLabel->setStyleSheet("font-size: 20px; font-weight: bold;");
    layout->addWidget(titleLabel);

    QLabel *infoLabel = new QLabel("用↑ ↓ ← →来控制蛇的移动，F3是加速，F4是减速，ESC退出，SPACE暂停。", this);
    infoLabel->setAlignment(Qt::AlignCenter);
    infoLabel->setWordWrap(true);
    infoLabel->setStyleSheet("font-size: 14px;");
    layout->addWidget(infoLabel);

    QPushButton *startButton = new QPushButton("开始游戏", this);
    startButton->setFixedSize(120, 40); // 设置按钮大小
    startButton->setStyleSheet("background-color: #4CAF50; color: white; border-radius: 10px; font-size: 16px;");
    connect(startButton, &QPushButton::clicked, this, &QDialog::accept);
    layout->addWidget(startButton, 0, Qt::AlignCenter); // 居中对齐按钮

    setLayout(layout);
}



