#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "model.h"
#include "golbal.h"
#include "billing.file.h"
#include "billing.service.h"
#include "tool.h"

// 添加账单
int addBilling(Billing billing) {
    return saveBilling(&billing, BILLINGPAYH);
}

// 查询账单
Billing* queryBilling(const char* pCardName, int* pIndex) {
    if (pCardName == NULL) return NULL;

	int count = getBillingCount(BILLINGPAYH);//获取账单数量
    if (count <= 0) return NULL;

    Billing* all = (Billing*)malloc(sizeof(Billing) * count);
    if (all == NULL) return NULL;

	if (readBillings(all, BILLINGPAYH, count) == FALSE) // 从文件 BILLINGPAYH 里把所有账单读到 all 中,如果失败，释放内存
    {
        free(all);
        return NULL;
	}
    for (int i = 0; i < count; ++i) {
		if (all[i].nDel == 0 && strcmp(all[i].aCardName, pCardName) == 0) // 查找未删除且卡号匹配的账单
        {
            Billing* res = (Billing*)malloc(sizeof(Billing));
            if (res == NULL) {
                free(all);
                return NULL;
			}
            *res = all[i];// 复制匹配的账单到结果
			if (pIndex) *pIndex = i;
            free(all);
			return res;// 返回匹配的账单
        }
    }
    free(all);
    return NULL;
}// 遍历查找匹配的账单

// 按时间范围查询账单
Billing* queryBillingsInRange(const char* pCardName, time_t tStart, time_t tEnd, int* pCount) {
    if (pCount) *pCount = 0;
	int total = getBillingCount(BILLINGPAYH);// 获取账单数量
    if (total <= 0) return NULL;

    Billing* all = (Billing*)malloc(sizeof(Billing) * total);
    if (!all) return NULL;
	if (readBillings(all, BILLINGPAYH, total) == FALSE) // 从文件 BILLINGPAYH 里把所有账单读到 all 中,如果失败，释放内存
    {
        free(all);
        return NULL;
    }

    int matches = 0;
    for (int i = 0; i < total; ++i) {
		if (all[i].nDel != 0) continue;// 已删除
		if (all[i].tEnd < tStart || all[i].tStart > tEnd) continue;// 不在时间范围
		if (pCardName && strcmp(all[i].aCardName, pCardName) != 0) continue;// 卡号不匹配
        matches++;
    }
    if (matches == 0) { free(all); return NULL; }

    Billing* res = (Billing*)malloc(sizeof(Billing) * matches);
    if (!res) { free(all); return NULL; }
    int idx = 0;
    for (int i = 0; i < total; ++i) {
		if (all[i].nDel != 0) continue;
        if (all[i].tEnd < tStart || all[i].tStart > tEnd) continue;
        if (pCardName && strcmp(all[i].aCardName, pCardName) != 0) continue;
		res[idx++] = all[i];// 复制匹配的账单到结果数组
    }
	if (pCount) *pCount = matches;// 返回匹配的账单数量
    free(all);
    return res;
}

// 查询盈利
float queryMerchantProfit(time_t tStart, time_t tEnd, int* pCount) {
    if (pCount) *pCount = 0;
	int total = getBillingCount(BILLINGPAYH);// 获取账单数量
    if (total <= 0) return 0.0f;

    Billing* all = (Billing*)malloc(sizeof(Billing) * total);
    if (!all) return 0.0f;
    if (readBillings(all, BILLINGPAYH, total) == FALSE) {
        free(all);
        return 0.0f;
	}// 遍历账单，累加符合条件的金额，并统计匹配的账单数量

    float sum = 0.0f;
    int matches = 0;
    for (int i = 0; i < total; ++i) {
        if (all[i].nDel != 0) continue;
        if (all[i].nStatus != 1) continue;
		if (all[i].tEnd < tStart || all[i].tStart > tEnd) continue;// 时间范围
		sum += all[i].fAmount;// 累加金额
		matches++;// 统计匹配的账单数量
    }
	if (pCount) *pCount = matches;// 返回匹配的账单数量
    free(all);
    return sum;
}

// 获取资金记录
int getMoneyRecordsInRange(int nType, time_t tStart, time_t tEnd, MoneyRecord** ppRecords, int* pCount) {
    if (ppRecords == NULL || pCount == NULL) return FALSE;
    *pCount = 0;
    *ppRecords = NULL;

    FILE* fp = fopen(MONEYRECORD_PATH, "r");
    if (fp == NULL) return FALSE;

    MoneyRecord* records = NULL;
    int capacity = 0;
    int count = 0;
    char line[256];

	while (fgets(line, sizeof(line), fp)) // 逐行读取资金记录文件
    {
		line[strcspn(line, "\n")] = '\0';// 去除行末的换行符
		if (strlen(line) == 0) continue;// 跳过空行

        MoneyRecord record = { 0 };
        long tTime = 0;
		sscanf(line, "%19[^#]##%d##%f##%ld", record.aCardName, &record.nType, &record.fAmount, &tTime);// 解析记录中的卡号、类型、金额和时间
		record.tTime = (time_t)tTime;// 将解析的时间转换为 time_t 类型
		// 根据类型和时间范围筛选记录
        if ((nType == -1 || record.nType == nType) && record.tTime >= tStart && record.tTime <= tEnd) {
            if (count >= capacity) {
				capacity = capacity == 0 ? 10 : capacity * 2;
                MoneyRecord* newRecords = (MoneyRecord*)realloc(records, sizeof(MoneyRecord) * capacity);
                if (newRecords == NULL) {
                    if (records) free(records);
                    fclose(fp);
                    return FALSE;
                }
                records = newRecords;
            }
			records[count++] = record;// 添加符合条件的记录
        }
    }
    fclose(fp);
    *ppRecords = records;
    *pCount = count;
    return TRUE;
}

// 获取统计信息
StatInfo getStatInfo(time_t tStart, time_t tEnd) {
    StatInfo stat = { 0 };

	stat.fTotalBilling = queryMerchantProfit(tStart, tEnd, &stat.nBillingCount);// 获取总营业额和账单数量

    MoneyRecord* records = NULL;
    int count = 0;
	// 获取充值记录
    if (getMoneyRecordsInRange(0, tStart, tEnd, &records, &count)) {
        for (int i = 0; i < count; i++) {
            stat.fTotalRecharge += records[i].fAmount;
			stat.nRechargeCount++;// 统计充值金额和次数
        }
        free(records);
    }
	// 获取退费记录
    if (getMoneyRecordsInRange(1, tStart, tEnd, &records, &count)) {
        for (int i = 0; i < count; i++) {
            stat.fTotalRefund += records[i].fAmount;
			stat.nRefundCount++;// 统计退费金额和次数
        }
        free(records);
    }
	// 计算净现金流
	stat.fNetCashFlow = stat.fTotalRecharge - stat.fTotalRefund;// 净现金流 = 充值金额 - 退费金额
	return stat;// 返回统计信息
}

// 获取月度统计
MonthlyStat* getMonthlyStats(int year, int* pCount) {
    if (pCount == NULL) return NULL;
    *pCount = 0;

    MonthlyStat monthly[12] = { 0 };
	// 初始化月份和年份
    for (int i = 0; i < 12; i++) {
        monthly[i].nYear = year;
        monthly[i].nMonth = i + 1;
    }
	// 获取账单数据并统计每月的营业额和账单数量
	int total = getBillingCount(BILLINGPAYH);// 获取账单数量
    if (total > 0) {
        Billing* all = (Billing*)malloc(sizeof(Billing) * total);
		if (all && readBillings(all, BILLINGPAYH, total))// 从文件 BILLINGPAYH 里把所有账单读到 all 中,如果失败，释放内存 
        {
            for (int i = 0; i < total; i++) {
                if (all[i].nDel == 0 && all[i].nStatus == 1) {
                    int y, m;
					getYearMonth(all[i].tEnd, &y, &m);// 从账单的结束时间提取年份和月份
                    if (y == year && m >= 1 && m <= 12) {
                        monthly[m - 1].fBilling += all[i].fAmount;
                        monthly[m - 1].nBillingCount++;
					}// 如果账单的结束时间在指定年份的某个月份内，累加该月的营业额和账单数量
                }
            }
            free(all);
        }
    }

    FILE* fp = fopen(MONEYRECORD_PATH, "r");
    if (fp) {
        char line[256];
		// 获取资金记录数据并统计每月的充值和退费金额
		while (fgets(line, sizeof(line), fp))// 逐行读取资金记录文件
        {
            line[strcspn(line, "\n")] = '\0';
            char name[20] = { 0 };
            int type = 0;
            float amount = 0;
            long tTime = 0;
			sscanf(line, "%19[^#]##%d##%f##%ld", name, &type, &amount, &tTime);// 解析记录中的卡号、类型、金额和时间
            int y, m;
			getYearMonth((time_t)tTime, &y, &m);// 从记录的时间提取年份和月份
            if (y == year && m >= 1 && m <= 12) {
                if (type == 0) {
					monthly[m - 1].fRecharge += amount;// 充值金额累加到对应月份
                }
                else {
					monthly[m - 1].fRefund += amount;// 退费金额累加到对应月份
                }
            }
        }
        fclose(fp);
    }

    *pCount = 12;
	MonthlyStat* result = (MonthlyStat*)malloc(sizeof(MonthlyStat) * 12);// 分配内存用于返回结果
    if (result) {
		memcpy(result, monthly, sizeof(MonthlyStat) * 12);// 将统计结果复制到返回的数组中
    }
    return result;
}
