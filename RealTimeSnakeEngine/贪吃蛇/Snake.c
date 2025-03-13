#define _CRT_SECURE_NO_WARNINGS 1

#include "Snake.h"

void SetPos(int x, int y)
{
	//获得设备句柄
	HANDLE handle = GetStdHandle(STD_OUTPUT_HANDLE);
	//根据句柄设置光标的位置
	COORD pos = { x,y };
	SetConsoleCursorPosition(handle, pos);
}

void WelcomeToGame()
{
	//欢迎信息
	SetPos(40,10);
	printf("欢迎来到贪吃蛇游戏\n");
	SetPos(41, 20);
	system("pause");
	system("cls");
	//功能介绍信息
	SetPos(20, 10);
	printf("用↑ . ↓ . ←  . →来控制蛇的移动，F3是加速，F4是减速\n");
	SetPos(20, 12);
	printf("加速可以得到更高的分数\n");
	SetPos(41, 20);
	system("pause");
	system("cls");

}

void CreateMap()
{
	int i = 0;
	//上
	SetPos(0, 0);
	for (i = 0; i <= 56; i += 2)
	{
		wprintf(L"%lc", WALL);
	}
	//下
	SetPos(0, 26);
	for (i = 0; i <= 56; i += 2)
	{
		wprintf(L"%lc", WALL);
	}
	//左
	for (i = 0; i <= 25; i ++)
	{
		SetPos(0, i);
		wprintf(L"%lc", WALL);
	}
	//右
	for (i = 0; i <= 25; i++)
	{
		SetPos(56, i);
		wprintf(L"%lc", WALL);
	}
}

void InitSnake(pSnake ps)
{
	//创建5个蛇身的节点
	pSnakeNode cur = NULL;
	int i = 0;
	for (i = 0; i < 5; i++)
	{
		cur=(pSnakeNode)malloc(sizeof(SnakeNode));
		if (cur == NULL)
		{
			perror("InitSnake()::malloc");
			return 0;
		}
		cur->x = POS_X + 2 * i;
		cur->y = POS_Y;
		cur->next = NULL;

		//头插法
		if (ps->pSnake == NULL)
		{
			ps->pSnake = cur;
		}
		else
		{
			cur->next = ps->pSnake;
			ps->pSnake = cur;

		}
	}

	//打印蛇
	cur = ps->pSnake;
	while (cur)
	{
		SetPos(cur->x, cur->y);
		wprintf(L"%lc", BODY);
		cur = cur->next;
	}

	//贪吃蛇其他信息初始化
	ps->dir = RIGHT;
	ps->Foodweight = 10;
	ps->pFood = NULL;
	ps->SleepTime = 200;
	ps->status = OK;
}

void CreateFood(pSnake ps)
{
	int x = 0;//x:2~54
	int y = 0;//y:1~25

again:
	do
	{
		x = rand() % 53 + 2;
		y = rand() % 24 + 1;
	} while (x % 2 != 0);

	//坐标和蛇身每个节点的坐标比较
	pSnakeNode cur = ps->pSnake;
	while (cur)
	{
		if (x == cur->x && y == cur->y)
		{
			goto again;
		}
		cur = cur->next;
	}

	//创建食物
	pSnakeNode pFood = (pSnakeNode)malloc(sizeof(SnakeNode));
	if (pFood == NULL)
	{
		perror("CreateFood::malloc()");
		return 0;
	}
	
	pFood->x = x;
	pFood->y = y;

	ps->pFood = pFood;
	SetPos(x, y);
	wprintf(L"%lc",FOOD);
}

void GameStart(pSnake ps)
{
	//设置控制台信息，窗口大小，窗口名
	system("mode con cols=100 lines=30");
	system("title 贪吃蛇小游戏");

	//设置光标隐藏
	HANDLE handle = GetStdHandle(STD_OUTPUT_HANDLE);
	CONSOLE_CURSOR_INFO CursorInfo;
	GetConsoleCursorInfo(handle, &CursorInfo);//获取控制台光标信息
	CursorInfo.bVisible = false;
	SetConsoleCursorInfo(handle, &CursorInfo);//设置控制台光标信息

	//打印欢迎信息
	WelcomeToGame();

	//绘制地图
	CreateMap();

	//初始化蛇
	InitSnake(ps);

	//创建食物，随机出现
	CreateFood(ps);
}

void PrintfHelpInfo()
{
	SetPos(60, 10);
	printf("不能穿墙，不能咬到自己");
	SetPos(60, 11);
	printf("用↑  ↓  ←   →来控制蛇的移动");
	SetPos(60, 12);
	printf("F3是加速，F4是减速");
	SetPos(60, 13);
	printf("ESC退出 SPACE暂停");
}

void pause()
{
	while (1)
	{
		Sleep(100);
		if (KEY_PRESS(VK_SPACE))
		{
			break;
		}
	}
}

int NextIsFood(pSnake ps, pSnakeNode pNext)
{
	if (ps->pFood->x == pNext->x && ps->pFood->y == pNext->y)
	{
		return 1;//是食物
	}
	else
		return 0;
}

void EatFood(pSnake ps, pSnakeNode pNext)
{
	pNext->next = ps->pSnake;
	ps->pSnake = pNext;

	pSnakeNode cur = ps->pSnake;
	while (cur)
	{
		SetPos(cur->x, cur->y);
		wprintf(L"%lc", BODY);
		cur = cur->next;
	}
	ps->Score += ps->Foodweight;
	free(ps->pFood);//释放旧食物
	CreateFood(ps);//新建食物
}

void NotEatFood(pSnake ps, pSnakeNode pNext)
{
	//头插法
	pNext->next = ps->pSnake;
	ps->pSnake = pNext;

	//释放尾节点
	pSnakeNode cur = ps->pSnake;
	while (cur->next->next)
	{
		SetPos(cur->x, cur->y);
		wprintf(L"%lc", BODY);
		cur = cur->next;
	}
	//将尾节点的位置打印成空白字符
	SetPos(cur->next->x, cur->next->y);
	printf("  ");

	free(cur->next);
	cur->next = NULL;
}

void KillByWall(pSnake ps)
{
	if (ps->pSnake->x == 0 ||
		ps->pSnake->x == 56 ||
		ps->pSnake->y == 0 ||
		ps->pSnake->y == 26)
	{
		ps->status = KILL_BY_WALL;
	}
}

void KillBySelf(pSnake ps)
{
	pSnakeNode cur = ps->pSnake->next;
	while (cur)
	{
		if (cur->x == ps->pSnake->x && cur->y == ps->pSnake->y)
		{
			ps->status = KILL_BY_SELF;
			return;
		}
		cur = cur->next;
	}
}

void SnakeMove(pSnake ps)
{
	pSnakeNode pNext=(pSnakeNode)malloc(sizeof(SnakeNode));
	if (pNext == NULL)
	{
		perror("SnakeMove()::malloc()");
		return ;
	}
	pNext->next = NULL;

	switch (ps->dir)
	{
	case UP:
		pNext->x = ps->pSnake->x;
		pNext->y = ps->pSnake->y - 1;
		break;
	case DOWN:
		pNext->x = ps->pSnake->x;
		pNext->y = ps->pSnake->y + 1;
		break;
	case LEFT:
		pNext->x = ps->pSnake->x - 2;
		pNext->y = ps->pSnake->y;
		break;
	case RIGHT:
		pNext->x = ps->pSnake->x + 2;
		pNext->y = ps->pSnake->y;
		break;
	}

	//下一个坐标是否是食物
	if (NextIsFood(ps, pNext))
	{
		//是食物就吃掉
		EatFood(ps,pNext);
	}
	else
	{
		//不是食物就走一步
		NotEatFood(ps,pNext);
	}
	//检测撞墙
	KillByWall(ps);

	//检测撞自己
	KillBySelf(ps);
}

void GameRun(pSnake ps)
{
	//打印帮助信息
	PrintfHelpInfo();

	do
	{
		//当前分数情况
		SetPos(62, 5);
		printf("总分%5d\n", ps->Score);
		SetPos(62, 6);
		printf("食物分值%2d\n", ps->Foodweight);
	
	    //检测按键
		if (KEY_PRESS(VK_UP) && ps->dir != DOWN)
		{
			ps->dir = UP;
		}
		else if (KEY_PRESS(VK_DOWN) && ps->dir != UP)
		{
			ps->dir = DOWN;
		}
		else if (KEY_PRESS(VK_LEFT) && ps->dir != RIGHT)
		{
			ps->dir = LEFT;
		}
		else if (KEY_PRESS(VK_RIGHT) && ps->dir != LEFT)
		{
			ps->dir = RIGHT;
		}
		else if (KEY_PRESS(VK_ESCAPE))
		{
			ps->status = ESC;
			break;
		}
		else if (KEY_PRESS(VK_SPACE))
		{
			pause();//暂停和恢复
		}
		else if (KEY_PRESS(VK_F3))
		{
			if(ps->SleepTime>=80)
			{
				ps->SleepTime -= 30;
				ps->Foodweight += 2;
			}
		}
		else if (KEY_PRESS(VK_F4))
		{
			if (ps->Foodweight>2)
			{
				ps->SleepTime += 30;
				ps->Foodweight -= 2;
			}
		}
	    //睡眠一下
		Sleep(ps->SleepTime);
	    //走一步
		SnakeMove(ps);
	} while (ps->status == OK);

	
}

void GameEnd(pSnake ps)
{
	SetPos(20, 12);
	switch (ps->status)
	{
	case ESC:
		printf("不玩算了\n");
		break;
	case KILL_BY_WALL:
		printf("你撞墙而亡，游戏结束\n");
		break;
	case KILL_BY_SELF:
		printf("你吃掉了你自己，游戏结束\n");
		break;
	}
	//释放链表资源
	pSnakeNode cur = ps->pSnake;
	pSnakeNode del = NULL;

	while (cur)
	{
		del = cur;
		cur = cur->next;
		free(del);	
	}
	free(ps->pFood);
	ps = NULL;
}
