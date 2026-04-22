#pragma once
#ifndef BILLING_FILE_H
#define BILLING_FILE_H

#include "model.h"

int saveBilling(const Billing* pBilling, const char* pPath);// 保存账单
int readBillings(Billing* pBilling, const char* pPath, int count);// 读取账单
int getBillingCount(const char* pPath);// 获取账单数量
int updateBilling(const Billing* pBilling, const char* pPath, int index);// 更新账单

#endif