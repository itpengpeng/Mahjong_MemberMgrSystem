#include <time.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "member_db.h"
#include "menu_ui.h"


void updateString(char* destination, const char* source, int n);


unsigned int get_id(void)
{
	MJ mj;
        unsigned int user_id;

        FILE* fp = fopen(MEMBER_INFO_FILE, "rb");

        if(fp == NULL)
        {
                return MEMBER_ID_BASE;
        }

        fseek(fp, -sizeof(mj), SEEK_END);

        if(fread(&mj, sizeof(mj), 1, fp) == 1)
        {
                user_id = mj.user_id + 1;
        }
        else
        {
                user_id = MEMBER_ID_BASE;
        }

        fclose(fp);

        return user_id;

}


void time_demo(long t);


typedef struct
{
	int year;
	int month;
	int day;
	int hour;
	int minute;
	int second;
} TimeInfo;


TimeInfo times;


// 开卡 
void user_reg(void)
{
	system("clear");

	MJ mj;

	printf("请输入卡号：");
	scanf("%s", mj.card_id);
	// 获取用户ID
	mj.user_id = get_id();
	printf("请输入姓名：");
	scanf("%s", mj.name);
	printf("请输入性别(0 女，1 男)：");
	int gender_input;
	scanf("%d", &gender_input);
	mj.gender = (gender_input == 0) ? GENDER_FEMALE : GENDER_MALE;	
	printf("请您输入生日(格式YYYY-MM-DD)：");
	scanf("%s", mj.birth_date);
	printf("请您输入手机号：");
	scanf("%s", mj.phone);
	// 注册时间
	mj.reg_time = time(NULL);
	time_demo(mj.reg_time);
	printf("注册时间为：%d-%d-%d %d:%d:%d \n", times.year, times.month, times.day, times.hour, times.minute, times.second);
	// 会员类型
	printf("请输入会员类型（0 为次卡，1 为月卡，2 为年卡）：");
	int type_input;
	while(1)
	{
		if(scanf("%d", &type_input) != 1)
		{
			while(getchar() != '\n');

			type_input = -1;
		}
		if(type_input != 0 && type_input != 1 && type_input != 2)
			printf("请您重新输入！\n");
		else
			break;
	}
	mj.type = type_input;
	// 到期时间
	if(mj.type == ANNUAL)
	{
		mj.expire_time = mj.reg_time + 31622400;
		time_demo(mj.expire_time);
		printf("年卡到期时间为：%d-%d-%d %d:%d:%d \n", times.year, times.month, times.day, times.hour, times.minute, times.second);
	}
	else if(mj.type == MONTHLY)
	{
		mj.expire_time = mj.reg_time + 2678400;
		time_demo(mj.expire_time);
		printf("月卡到期时间为：%d-%d-%d %d:%d:%d \n", times.year, times.month, times.day, times.hour, times.minute, times.second);
	}
	else if(mj.type == TIMES)
	{
		printf("请输入次卡次数：");
		scanf("%d", &mj.remain_cnt);
	}
	//初次登录时间
	mj.login_time = mj.reg_time;
	// 卡片状态(0 正在使用，1 已删除)
	mj.delete_state = 0;

	FILE* fp = fopen(MEMBER_INFO_FILE, "ab");

        if(fp == NULL)
        {
                perror("会员注册失败");
                return;
        }

        fwrite(&mj, sizeof(mj), 1, fp);

        fclose(fp);

        printf("\n注册会员成功！\n");


}


// 删除会员信息 
void user_del()
{
	system("clear");

	char user_id[20];
	MJ mj;
	printf("请输入您要删除的卡号/姓名/手机号：");
	scanf("%s", user_id);
	getchar();
	
	FILE* fp = fopen(MEMBER_INFO_FILE, "r+");
	
	if(fp == NULL)
	{
		printf("卡片未注册。");
		return;
	}	
	while(fread(&mj, sizeof(mj), 1, fp) == 1)
	{
		if(strcmp(mj.card_id, user_id) == 0 || strcmp(mj.name, user_id) == 0 || strcmp(mj.phone, user_id) == 0)
			break;
	}
	if(feof(fp))
	{	
		printf("卡片未注册。");
	}
	else
	{
		char str;

		printf("\n要注销的会员如下：\n");
		user_sea(mj.card_id, 1);
		printf("\n是否要注销此会员(Y/N)\n");
		str = getchar();
		if(str == 'Y' || str == 'y')
		{
			mj.delete_state = 1;
			fseek(fp, -sizeof(mj), SEEK_CUR);
			fwrite(&mj, sizeof(mj), 1, fp);
			printf("\n会员已注销\n");
		}
	}

	fclose(fp);
	printf("\n\n");
}


// 修改用户信息
void user_mod()
{
	system("clear");

	MJ mj;
	char user_id[20];
	printf("\n请输入要修改用的卡号/姓名/手机号：");
	scanf("%s", user_id);
	getchar();
	FILE* fp = fopen(MEMBER_INFO_FILE, "r+b");
	
	if(fp == NULL)
	{
		printf("卡片未注册，请联系管理员\n");
		return;
	}

	while(fread(&mj, sizeof(mj), 1, fp) == 1)
	{
		if(strcmp(mj.card_id, user_id) == 0 || strcmp(mj.name, user_id) == 0 || strcmp(mj.phone, user_id) == 0)
			break;
	}

	if(feof(fp))
	{
		printf("卡片未注册，请联系管理员\n");
	}
	else
	{
		printf("\n修改的信息如下：\n");
		printf("0.退出修改\n");
		printf("1.修改手机号\n");
		printf("2.修改会员类型\n");
		printf("3.修改次数或到期时间\n");

		int op;
		while(1)
		{
			printf("\n\n>:");

			if(scanf("%d", &op) != 1)
			{
				while(getchar() != '\n');

				op = -1;
			}
			switch(op)
			{
				case 0:
					{
						printf("退出修改\n");
						fseek(fp, -sizeof(mj), SEEK_CUR); // 回退到当前记录
						fwrite(&mj, sizeof(mj), 1, fp);
						fflush(fp);
						fclose(fp);
						printf("\n\n");
						root_ui(mj.card_id, 0);
					}
				case 1:
					{
						printf("请输入新手机号：");
						char new_phone[12];
						scanf("%s", new_phone);
						updateString(mj.phone, new_phone, sizeof(new_phone));
						if(strcmp(mj.phone, new_phone) == 0)
							printf("更新成功！\n");
						break;
					}
				case 2:
					{
						int input;
						if(mj.type == TIMES)
						{
							printf("请输入更改会员类型(1 月卡 2 年卡)：");
							scanf("%d", &input);
							mj.type = input;
							mj.reg_time = time(NULL);
							if(mj.type == MONTHLY)
							{
								mj.expire_time = mj.reg_time + 2678400;
								time_demo(mj.expire_time);
								printf("到期时间为：%d-%d-%d %d:%d:%d \n", times.year, times.month + 1, times.day, times.hour, times.minute, times.second);
							}
							else if(mj.type == ANNUAL)	
							{
								mj.expire_time = mj.reg_time + 31622400;
								time_demo(mj.expire_time);
								printf("到期时间为：%d-%d-%d %d:%d:%d \n", times.year, times.month, times.day, times.hour, times.minute, times.second);
							}
						}
						else if(mj.type == MONTHLY)
						{	
							printf("请输入更改会员类型(0 次卡 2 年卡)：");
							scanf("%d", &input);
							mj.type = input;
							mj.reg_time = time(NULL);
							time_demo(mj.reg_time);
							if(mj.type == TIMES)
							{
									printf("请输入次数：");
									scanf("%d", &mj.remain_cnt);
							}
							else if(mj.type == ANNUAL)	
							{
								mj.expire_time = mj.reg_time + 31622400;
								time_demo(mj.expire_time);
								printf("到期时间为：%d-%d-%d %d:%d:%d \n", times.year, times.month, times.day, times.hour, times.minute, times.second);
							}
						}
						else if(mj.type == ANNUAL)
						{
							printf("请输入更改会员类型(0 次卡 1 月卡)：");
							scanf("%d", &input);
							mj.type = input;
							mj.reg_time = time(NULL);
							time_demo(mj.reg_time);
							if(mj.type == TIMES)
							{
									printf("请输入次数：");
									scanf("%d", &mj.remain_cnt);
							}
							else if(mj.type == MONTHLY)	
							{
								mj.expire_time = mj.reg_time + 2678400;
								time_demo(mj.expire_time);
								printf("到期时间为：%d-%d-%d %d:%d:%d \n", times.year, times.month, times.day, times.hour, times.minute, times.second);
							}
					
						}
						break;
					}
				case 3:
					{
						if(mj.type == TIMES)
						{
							printf("请输入修改次数：");
							scanf("%d", &mj.remain_cnt);
						}
						else if(mj.type == MONTHLY)
						{
							int month;
							printf("请输入要增加的月份：");
							scanf("%d", &month);
							getchar();
							mj.expire_time = mj.expire_time + 2678400 * month;
							time_demo(mj.expire_time);
							printf("到期时间为：%d-%d-%d %d:%d:%d \n", times.year, times.month, times.day, times.hour, times.minute, times.second);
						}
						else if(mj.type == ANNUAL)
						{
							int year;
							printf("请输入要增加的年份：");
							scanf("%d", &year);
							getchar();
							mj.expire_time = mj.expire_time + 31622400 * year;
							time_demo(mj.expire_time);
							printf("到期时间为：%d-%d-%d %d:%d:%d \n", times.year, times.month, times.day, times.hour, times.minute, times.second);
						}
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

	fseek(fp, -sizeof(mj), SEEK_CUR); // 回退到当前记录
	fwrite(&mj, sizeof(mj), 1, fp);
	fflush(fp);
	fclose(fp);

	printf("\n\n");
}

// 查询用户信息
void user_sea(char* user_id, int n)
{
	system("clear");

	MJ mj;
	char str[20];


	if(n == 1)
	{
		strcpy(str, user_id);
	}
	else
	{
		printf("\n请输入卡号/性名/手机号：");
		scanf("%s", str);
		getchar();
	}
	FILE* fp = fopen(MEMBER_INFO_FILE, "rb");
	
	if(fp == NULL)
	{
		printf("卡片未注册，请联系管理员！\n");
		return;
	}
	while(fread(&mj, sizeof(mj), 1, fp) == 1)
	{
		if(strcmp(mj.card_id, str) == 0 || strcmp(mj.phone, str) == 0 || strcmp(mj.name, str) == 0)
			break;
	}
	
	if(feof(fp))
	{
		printf("卡片未注册，请联系管理员！\n");
	}
	else if(mj.delete_state == 0)
	{
		if(mj.type == TIMES)
		{
			printf("尊贵的次卡会员您好！您的信息如下：\n");
			printf("卡号：%s\n", mj.card_id);
			printf("会员ID：%d\n", mj.user_id);
			printf("姓名：%s\n", mj.name);
			printf("性别：%s\n", mj.gender == GENDER_MALE ? "男" : "女");
			printf("生日：%s\n", mj.birth_date);
			printf("手机号：%s\n", mj.phone);
			time_demo(mj.reg_time);
			printf("注册时间为：%d-%d-%d %d:%d:%d \n", times.year, times.month, times.day, times.hour, times.minute, times.second);
			printf("剩余次数：%d\n", mj.remain_cnt);
			time_demo(mj.login_time);
			printf("上次登录时间为：%d-%d-%d %d:%d:%d \n", times.year, times.month, times.day, times.hour, times.minute, times.second);
		}
		else if(mj.type == MONTHLY)
		{
			printf("尊贵的月卡会员您好！您的信息如下：\n");
			printf("卡号：%s\n", mj.card_id);
			printf("会员ID：%d\n", mj.user_id);
			printf("姓名：%s\n", mj.name);
			printf("性别：%s\n", mj.gender == GENDER_MALE ? "男" : "女");
			printf("生日：%s\n", mj.birth_date);
			printf("手机号：%s\n", mj.phone);
			time_demo(mj.reg_time);
			printf("注册时间为：%d-%d-%d %d:%d:%d \n", times.year, times.month, times.day, times.hour, times.minute, times.second);
			time_demo(mj.expire_time);
			printf("月卡到期时间为：%d-%d-%d %d:%d:%d \n", times.year, times.month, times.day, times.hour, times.minute, times.second);
			time_demo(mj.login_time);
			printf("上次登录时间为：%d-%d-%d %d:%d:%d \n", times.year, times.month, times.day, times.hour, times.minute, times.second);
		}
		else if(mj.type == ANNUAL)
		{
			printf("尊贵的年卡会员您好！您的信息如下：\n");
			printf("卡号：%s\n", mj.card_id);
			printf("会员ID：%d\n", mj.user_id);
			printf("姓名：%s\n", mj.name);
			printf("性别：%s\n", mj.gender == GENDER_MALE ? "男" : "女");
			printf("生日：%s\n", mj.birth_date);
			printf("手机号：%s\n", mj.phone);
			time_demo(mj.reg_time);
			printf("注册时间为：%d-%d-%d %d:%d:%d \n", times.year, times.month, times.day, times.hour, times.minute, times.second);
			time_demo(mj.expire_time);
			printf("年卡到期时间为：%d-%d-%d %d:%d:%d \n", times.year, times.month, times.day, times.hour, times.minute, times.second);
			time_demo(mj.login_time);
			printf("上次登录时间为：%d-%d-%d %d:%d:%d \n", times.year, times.month, times.day, times.hour, times.minute, times.second);
		}
	}
	else if(mj.delete_state == 1)
	{
		printf("此卡已注销，请联系工作人员！\n");
	}	

	fclose(fp);

	printf("\n\n");	
}

// 计算注册时间
void time_demo(long t)
{
	int year = 1970, month = 1, day = 1, total_days, d;

	total_days = t / (24 * 60 * 60);

	for(d = 0; d < total_days; d++)
	{
		day++;
		if(month == 2)
		{
			if((year % 4 == 0 && year % 100 != 0) || year % 400 == 0)
			{
				if(day == 30)
				{
					day = 1;
					month++;
				}
			}
			else
			{
				if(day == 29)
				{
					day = 1;
					month++;
				}
			}
		}
		else if(month == 4 || month == 6 || month == 9 || month == 11)
		{
			if(day == 31)
			{
				day = 1;
				month++;
			}
		}
		else
		{
			if(day == 32)
			{
				day = 1;
				month++;

				if(month == 13)
				{
					month = 1;
					year++;
				}
			}
		}

	}

	int hour = (t / 3600 + 8) % 24;
	int minute = t / 60 % 60;
	int second = t % 60;

	times.year = year;
	times.month = month;
	times.day = day;
	times.hour = hour;
	times.minute = minute;
	times.second = second;

}


// 字符串替换（电话信息更改）
void updateString(char* destination, const char* source, int n)
{
	for(int i = 0; i < n; i++)
	{
		destination[i] = source[i];
	}
}
