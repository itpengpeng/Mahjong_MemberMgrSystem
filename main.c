#include <stdio.h>
#include <string.h>
#include <stdlib.h>


#include "auth.h"
#include "menu_ui.h"
#include "common.h"	// 工具文件


int main()
{

	system("clear");
	char name_id[50];

	print_center("某某棋牌系统，欢迎您的使用！\n\n");
	
	printf("请登录。\n");
	printf("请输入用户名或ID或手机号：");
	scanf("%s", name_id);
	getchar();
	
	int n = auth_verify_login(name_id);


	if(n == 0)
	{
		if(strcmp(name_id, "root") == 0)
		{
			root_ui(name_id, n);
		}
		else
		{
			printf("\n是否办理会员卡（y/n）\n");
			while(1)
			{
				printf(">:");
				char c = getchar();
				if(c == 'y' || c == 'Y')
				{
					root_ui(name_id, n);
					break;
				}
				else if(c == 'n' || c == 'N')
				{
					printf("\n感谢您的使用，期待下次光临！\n");
					break;
				}
				else
				{
					getchar();
					printf("输入错误，请您重新输入！\n");
				}
			}
		}
	}	
	else if(n == 1)
	{
		user_ui(name_id, n);
	}

	return 0;
}
