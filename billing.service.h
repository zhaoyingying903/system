#pragma once
#ifndef BILLING_SERVICE_H
#define BILLING_SERVICE_H

#include "model.h"
#include <time.h>


int addBilling(Billing billing);// 添加账单
Billing* queryBilling(const char* pCardName, int* pIndex);// 查询账单
Billing* queryBillingsInRange(const char* pCardName, time_t tStart, time_t tEnd, int* pCount);// 按时间范围查询账单
float queryMerchantProfit(time_t tStart, time_t tEnd, int* pCount);// 查询盈利
int getMoneyRecordsInRange(int nType, time_t tStart, time_t tEnd, MoneyRecord** ppRecords, int* pCount);// 获取资金记录
StatInfo getStatInfo(time_t tStart, time_t tEnd);// 获取统计信息
MonthlyStat* getMonthlyStats(int year, int* pCount);// 获取月度统计


#endif