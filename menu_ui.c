#include <stdio.h>
#include <stdlib.h>
#include "member_db.h"


void root_ui(char* user_id, int n)
{

	system("clear");

	// 管理员 CUI 菜单式界面
	int op;

	while(1)
	{	
		printf("操作说明：\n");
		printf("1.开卡\n");
		printf("2.删除会员信息\n");
		printf("3.更改会员信息\n");
		printf("4.查询会员信息\n");
		printf("0.退回系统\n");

		printf("\n:>");
		if(scanf("%d", &op) != 1)
		{
			while(getchar() != '\n');

			op = -1;
		}

		switch(op)
		{
			case 0:
				{
					printf("感谢您的使用，期待您的下次使用！\n");
					exit(0);
				}
			case 1:
				{
					// 开卡
					user_reg();
					break;
				}
			case 2:
				{
					// 删除会员信息
					user_del();
					break;
				}
			case 3:
				{
					// 修改会员信息
					user_mod();
					break;
				}
			case 4:
				{
					// 查询会员信息
					user_sea(user_id, n);
					break;
				}
				break;

			default:
				{
					printf("输入错误，请您重新输入！\n");
				}
		}
	}
}


void user_ui(char* user_id, int n)
{
	// 用户 CUI 菜单式界面
	int op;

	printf("操作说明：\n");
	printf("1.查询会员信息\n");
	printf("0.退出系统");
	while(1)
	{
		printf("\n:>");
		if(scanf("%d", &op) != 1)
		{
			while(getchar() != '\n');

			op = -1;
		}

		switch(op)
		{
			case 0:
				{
					// 退出
					printf("感谢您的使用，期待您的下次使用！\n");
					exit(0);
				}
			case 1:
				{
					// 查询会员信息
					user_sea(user_id, n);
				}
				break;

			default:
				{
					printf("输入错误，请您重新输入！\n");		
				}

		}
	}
}
