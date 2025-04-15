#ifndef GAMEWIDGET_H
#define GAMEWIDGET_H

#include <QWidget>
#include "snake.h"

class GameWidget : public QWidget
{
    Q_OBJECT
public:
    explicit GameWidget(QWidget *parent = nullptr);

protected:
    void paintEvent(QPaintEvent *) override;
    void keyPressEvent(QKeyEvent *event) override;

private slots:
    void updateGame();

private:
    Snake *snake;
    QTimer *gameTimer;
};

#endif // GAMEWIDGET_H
