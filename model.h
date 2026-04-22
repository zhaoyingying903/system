#pragma once                      
#ifndef MODEL_H                   
#define MODEL_H                   
#include <time.h>                 

// 卡状态常量定义
#define CARD_STATUS_IDLE      0   // 空闲
#define CARD_STATUS_USING     1   // 上机中


// 卡片结构体
typedef struct Card {
    char aName[20];               // 卡号（6位数字）
    char aPwd[20];                // 密码（6-16位数字+字母）
	int nStatus;                  // 卡状态：0空闲，1上机中
    int nUseCount;                // 使用次数
    float fBalance;               // 余额（元）
    int nDel;                     // 删除标记：0正常，1已删除
    float fTotaluse;              // 累计消费金额
    time_t tStart;                // 开卡时间
    time_t tEnd;                  // 有效期结束时间
    time_t tLastuse;              // 最后使用时间
    time_t tCancel;               // 注销时间
} Card;

// 账单结构体
typedef struct Billing {
    char aCardName[20];           // 卡号
    time_t tStart;                // 上机时间
    time_t tEnd;                  // 下机时间
    float fAmount;                // 本次消费金额
    int nStatus;                  // 结算状态：0未结算，1已结算
    int nDel;                     // 删除标记：0正常，1已删除
    char aDesc[100];              // 描述信息
} Billing;

// 充值退费记录结构体
typedef struct MoneyRecord {
    char aCardName[20];           // 卡号
    int nType;                    // 类型：0充值，1退费
    float fAmount;                // 金额
    time_t tTime;                 // 时间
    char aDesc[100];              // 描述
} MoneyRecord;

// 上机信息结构体
typedef struct LogonInfo {
    char aCardName[20];           // 卡号
    float fBalance;               // 余额
    time_t tLogon;                // 上机时间
} LogonInfo;

// 下机信息结构体
typedef struct SettleInfo {
    char aCardName[20];           // 卡号
    float fAmount;                // 本次消费金额
    time_t tStart;                // 上机时间
    time_t tEnd;                  // 下机时间
    float fBalance;               // 结算后余额
} SettleInfo;

// 统计信息结构体
typedef struct StatInfo {
    float fTotalBilling;          // 总营业额
    float fTotalRecharge;         // 总充值
    float fTotalRefund;           // 总退费
    float fNetCashFlow;           // 净现金流
    int nBillingCount;            // 账单数量
    int nRechargeCount;           // 充值次数
    int nRefundCount;             // 退费次数
} StatInfo;

// 月度统计结构体
typedef struct MonthlyStat {
    int nYear;                    // 年份
    int nMonth;                   // 月份
    float fBilling;               // 月营业额
    int nBillingCount;            // 月账单数
    float fRecharge;              // 月充值金额
    int nRechargeCount;           // 月充值次数
    float fRefund;                // 月退费金额
    int nRefundCount;             // 月退费次数
} MonthlyStat;

// 卡片链表节点结构体
typedef struct CardNode {
    Card data;                    // 节点存储的卡片数据
    struct CardNode* next;        // 指向下一个节点的指针
} CardNode, * IpCardNode;

#endif                            // 结束条件编译