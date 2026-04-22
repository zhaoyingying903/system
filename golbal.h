#pragma once                      
#ifndef GLOBAL_H                  
#define GLOBAL_H                  

#define FALSE 0                   
#define TRUE 1                    
#define TIMELENGTH 20             // 时间字符串长度

#define CARDPATH "data\\card.txt"          // 卡片数据文件路径
#define BILLINGPAYH "data\\billing.ams"    // 账单数据文件路径
#define MONEYRECORD_PATH "data\\money.txt" // 充值退费记录文件路径

#define UNIT 15                   // 计费单位（秒），每15分钟一个计费周期
#define CHARGE 0.5                // 每单位费用（元）

#define CARD_NO_LEN 6         // 卡号长度
#define PWD_MIN_LEN 6             // 密码最小长度
#define PWD_MAX_LEN 16            // 密码最大长度
#define MAX_BALANCE 10000.0f      // 最大余额上限（元）

#endif                            