#define _CRT_SECURE_NO_WARNINGS 1

#include <stdio.h>
#include <stdlib.h>
#include <windows.h>
#include <locale.h>
#include <stdbool.h>

#define WALL L'□'
#define BODY L'●'
#define FOOD L'★'

//蛇默认的起始坐标
#define POS_X 24
#define POS_Y 5

#define KEY_PRESS(VK) ((GetAsyncKeyState(VK)&0x1)?1:0)

//游戏的状态枚举
enum GAME_STATUS
{
	OK = 1,//正常运行
	ESC,//按esc正常退出
	KILL_BY_WALL,//撞墙
	KILL_BY_SELF//撞自己
};

//蛇行走的方向枚举
enum DIRECTION
{
	UP=1,
	DOWN,
	LEFT,
	RIGHT
};

//蛇身节点的定义
typedef struct SnakeNode
{
	int x;
	int y;
	struct SnakeNode* next;
}SnakeNode, * pSnakeNode;//指向蛇身节点的指针类型

//贪吃蛇信息维护
typedef struct Snake
{
	pSnakeNode pSnake;//维护整条蛇的指针,指向蛇头的
	pSnakeNode pFood;//指向食物的指针
	int Score;//当前累计分数
	int Foodweight;//一个食物的分数
	int SleepTime;//蛇休眠的时间，休眠时间越短速度越快
	enum GAME_STATUS status;//游戏当前状态
	enum DIRECTION dir;//蛇当前走的方向

}Snake, * pSnake;

void SetPos(int x, int y);//定位控制台的光标位置
void GameStart(pSnake ps);//游戏开前的准备
void WelcomeToGame();//欢迎界面
void CreateMap();//绘制地图
void InitSnake(pSnake ps);//初始化贪吃蛇
void CreateFood(pSnake ps);//创建食物
void GameRun(pSnake ps);//游戏启动
void PrintfHelpInfo();//打印帮助信息
void SnakeMove(pSnake ps);//蛇移动的函数，每次走一步
int NextIsFood(pSnake ps,pSnakeNode pNext);//判断下一个节点是否是食物
void EatFood(pSnake ps,pSnakeNode pNext);//下一节点是食物就吃掉
void NotEatFood(pSnake ps, pSnakeNode pNext);//下一节点不是食物就走一步
void KillByWall(pSnake ps);//检测是否撞墙
void KillBySelf(pSnake ps);//检测是否撞自己
void GameEnd(pSnake ps);//游戏结束的善后工作,资源释放


