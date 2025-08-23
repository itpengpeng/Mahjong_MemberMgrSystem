#include <stdbool.h>
#include <time.h>


#ifndef MEMBER_DB_H
#define MEMBER_DB_H


#define MEMBER_INFO_FILE "./data/members.dat"
#define MEMBER_ID_BASE 100001


typedef enum
{
        //GENDER_UNKNOW,        // 未知
        GENDER_MALE,            // 男
        GENDER_FEMALE           // 女
}Gender;


typedef enum
{
        TIMES = 0,              // 次卡
        MONTHLY,                // 月卡
        ANNUAL                  // 年卡

}MemberType;


typedef struct
{
        char card_id[20];       // 卡号
        int user_id;            // 用户ID

        char name[50];          // 姓名         
        Gender gender;          // 枚举性别
        char birth_date[11];    // 生日
        char phone[12];         // 手机号

        time_t reg_time;        // 注册时间
        MemberType type;        // 会员类型
        int remain_cnt;         // 次卡剩余次数
        time_t expire_time;     // 到期时间
        time_t login_time;      // 登录时间
        int delete_state;       // 删除状态，0 表示未删除，1 表示已删除
} MJ;



void user_reg();
void user_del();
void user_mod();
void user_sea();


#endif
