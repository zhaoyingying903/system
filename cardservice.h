#pragma once
#pragma once
#ifndef CARD_SERVICE_H
#define CARD_SERVICE_H

#include "model.h"

extern IpCardNode cardList;       //跨文件使用全局变量
int initCardList();// 初始化卡片链表
void releaseCardList();// 释放卡片链表内存
int addCard(Card card);// 添加卡片
Card* queryCard(const char* pName);// 精确查询卡片
Card* queryCards(const char* pName, int* pIndex);// 模糊查询卡片
Card* queryCardsByTimeRange(time_t tStart, time_t tEnd, int* pCount);// 按开卡时间范围查询
int getCard();// 刷新链表
int doLogon(const char* pName, const char* pPwd, LogonInfo* pLogonInfo);// 上机
int doSettle(const char* pName, const char* pPwd, SettleInfo* pSettleInfo);// 下机
void doAddMoney(void);// 充值
void doRefundMoney(void);// 退费
int cancelCard(const char* pName, const char* pPwd);// 注销卡
int restoreCard(const char* pName);// 恢复注销卡

#endif