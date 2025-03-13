#define _CRT_SECURE_NO_WARNINGS 1

#include "Snake.h"

void test()
{
	//创建贪吃蛇
	int ch = 0;
	do
	{
		Snake snake = { 0 };
		GameStart(&snake);//游戏开始前的初始化
		GameRun(&snake);//游戏启动
		GameEnd(&snake);//游戏结束的善后工作
		SetPos(20, 15);
		printf("是否再来一局(Y/N):");
		ch = getchar();
		getchar();
	} while (ch == 'Y' || ch == 'y');
}

int main()
{
	//修改适配本地中文环境
	setlocale(LC_ALL, "");
	
	test();//游戏的测试
	SetPos(0, 26);
	return 0;
}