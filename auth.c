#include <stdio.h>
#include <string.h>
#include "member_db.h"
#define ADMIN_NAME "root"
#define ADMIN_PWD "123456"


int auth_verify_login(char* user_id)
{
	// 管理员登录
	if(strcmp(user_id, ADMIN_NAME) == 0)
	{
		char user_pwd[50];
		while(1)
		{
			printf("请输入密码：");
			scanf("%s", user_pwd);
			if(strcmp(user_pwd, ADMIN_PWD) == 0)
			{
				printf("登陆成功！\n");
				return 0;
			}
			else
			{
				printf("登陆失败，输入密码错误！\n");
			}
		}
	}
	// 会员登陆
	MJ mj;

	FILE* fp = fopen(MEMBER_INFO_FILE, "rb");
	if(fp == NULL)
	{
		printf("卡片未注册，请联系管理员！\n");
	}
	 while(fread(&mj, sizeof(mj), 1, fp) == 1)
        {
                if(strcmp(mj.card_id, user_id) == 0 || strcmp(mj.name, user_id) == 0 || strcmp(mj.phone, user_id) == 0)
                       	break;
        }

	if(feof(fp))
	{
		printf("卡片未注册，请联系管理员！\n");
	}
	else
	{
		return 1;
	}
	

	fclose(fp);
}
