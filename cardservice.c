#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "model.h"
#include "golbal.h"
#include "cardfile.h"
#include "cardservice.h"
#include "billing.file.h"
#include "billing.service.h"
#include "tool.h"

IpCardNode cardList = NULL;       // 链表头指针

// 保存充值/退费记录
int saveMoneyRecord(const char* pCardName, int nType, float fAmount) {
    FILE* fp = fopen(MONEYRECORD_PATH, "a");
    if (fp == NULL) {
        fp = fopen(MONEYRECORD_PATH, "w");
        if (fp == NULL) return FALSE;
    }
    fprintf(fp, "%s##%d##%.2f##%ld\n", pCardName, nType, fAmount, (long)time(NULL));
    fclose(fp);
    return TRUE;
}

// 初始化卡片链表
int initCardList() {
    int count = getCardCount(CARDPATH); //获取文件中卡片数量
    if (count <= 0) {
        cardList = NULL;
        return TRUE;
    }//如果没有卡片，链表为空

    Card* allCards = (Card*)malloc(sizeof(Card) * count); // 动态分配数组，读取所有卡片
    if (allCards == NULL) return FALSE;
    if (readCard(allCards, CARDPATH) == FALSE) {
        free(allCards);
        return FALSE;
    }//从文件 CARDPATH 里把所有卡读到 allCards 中,如果失败，释放内存

    //cardList = NULL;
    for (int i = count - 1; i >= 0; i--) {
        IpCardNode newNode = (IpCardNode)malloc(sizeof(CardNode));// 创建新节点
        if (newNode == NULL) {
            releaseCardList();
            free(allCards);// 释放已创建的节点
            return FALSE;
        }
        newNode->data = allCards[i];// 复制数据
        newNode->next = cardList; // 新节点指向当前头节点（头插法）
        cardList = newNode; // 更新头节点为新节点
    }//倒序遍历数组，头插法构建链表
    free(allCards);
    return TRUE;
}

// 释放卡片链表
void releaseCardList() {
	IpCardNode p = cardList;//指向节点的指针，从链表头开始遍历
    while (p != NULL) {
		IpCardNode temp = p;
        p = p->next;
        free(temp);
    }
    cardList = NULL;
}

// 添加卡片
int addCard(Card card) {
    card.nStatus = CARD_STATUS_IDLE; // 状态：空闲
    card.nUseCount = 0;// 使用次数：0
    card.fTotaluse = 0;// 累计消费：0
    card.nDel = 0; // 删除标记：正常
    card.tStart = time(NULL);  // 开卡时间：当前时间
    card.tCancel = 0; // 注销时间

    struct tm tmBuf = *localtime(&card.tStart);// 获取当前时间的tm结构体, 解引用指针，将结构体的内容复制到 tmBuf 中
	tmBuf.tm_year += 1; // 年份加1,计算有效期为1年
    card.tEnd = mktime(&tmBuf); // 转换为时间戳
    card.tLastuse = card.tStart;   // 最后使用时间设为开卡时间

    if (saveCard(&card, CARDPATH) == FALSE) {
        printf("保存卡片失败！\n");
        return FALSE;
    }//保存到文件

	IpCardNode newNode = (IpCardNode)malloc(sizeof(CardNode));// 创建新节点
    if (newNode == NULL) return FALSE;
	newNode->data = card;// 复制数据
	newNode->next = cardList;// 新节点指向当前头节点
    cardList = newNode;// 添加到链表

    return TRUE;
}

// 精确查询卡片
Card* queryCard(const char* pName) {
    if (pName == NULL) return NULL;

	IpCardNode p = cardList;//指向节点的指针，从链表头开始遍历
    while (p != NULL) {
		if ( strcmp(p->data.aName, pName) == 0) // 遍历每个节点,未删除且卡号匹配
        {
           
			Card* result = (Card*)malloc(sizeof(Card));// 动态分配内存保存结果
			if (result) *result = p->data;// 复制数据到结果
            return result;
        } // 遍历每个节点,未删除且卡号匹配
		p = p->next;// 未找到，继续遍历下一个节点
	}// 遍历结束未找到匹配的卡片
    return NULL;
}

// 模糊查询卡片
Card* queryCards(const char* pName, int* pIndex) {
    if (pName == NULL || pIndex == NULL) return NULL;
    *pIndex = 0;

    int matchCount = 0;
    IpCardNode p = cardList;
    while (p != NULL) {
        if (p->data.nDel == 0&&strstr(p->data.aName, pName) != NULL) {
            matchCount++;
        }
        p = p->next;
    }

    if (matchCount == 0) return NULL;

    Card* result = (Card*)malloc(sizeof(Card) * matchCount);
    if (result == NULL) return NULL;

    p = cardList;
    int idx = 0;
    while (p != NULL && idx < matchCount) {
        if (p->data.nDel == 0 && strstr(p->data.aName, pName) != NULL) {
            result[idx++] = p->data;
        }
        p = p->next;
    }

    *pIndex = matchCount;
    return result;
}

// 按开卡时间范围查询
Card* queryCardsByTimeRange(time_t tStart, time_t tEnd, int* pCount) {
    if (pCount == NULL) return NULL;
    *pCount = 0;

    int matchCount = 0;
    IpCardNode p = cardList;
    while (p != NULL) {
        if (p->data.nDel == 0 && p->data.tStart >= tStart && p->data.tStart <= tEnd) {
            matchCount++;
        }
        p = p->next;
    }

    if (matchCount == 0) return NULL;

    Card* result = (Card*)malloc(sizeof(Card) * matchCount);
    if (result == NULL) return NULL;

    p = cardList;
    int idx = 0;
    while (p != NULL && idx < matchCount) {
        if (p->data.nDel == 0 && p->data.tStart >= tStart && p->data.tStart <= tEnd) {
            result[idx++] = p->data;
        }
        p = p->next;
    }

    *pCount = matchCount;
    return result;
}

// 刷新链表
int getCard() {
    releaseCardList();
    return initCardList();
}

// 上机
int doLogon(const char* pName, const char* pPwd, LogonInfo* pLogonInfo) {
    if (pName == NULL || pPwd == NULL || pLogonInfo == NULL) return FALSE;

    IpCardNode p = cardList;
    int index = 0;
    while (p != NULL) {
        if (strcmp(p->data.aName, pName) == 0) {
            if (p->data.nDel == 1) {
                printf("卡片已注销，无法上机！\n");
                return FALSE;
            }
            if (strcmp(p->data.aPwd, pPwd) != 0) {
                printf("密码错误！\n");
                return FALSE;
            }
            if (p->data.nStatus == CARD_STATUS_USING) {
                printf("卡片已经上机！(^人^)\n");
                return FALSE;
            }
            if (p->data.fBalance < CHARGE) {
                printf("余额不足，请充值！当前余额：%.2f元\n", p->data.fBalance);
                return FALSE;
            }

            p->data.nStatus = CARD_STATUS_USING;
            p->data.tLastuse = time(NULL);

            if (updateCard(&p->data, CARDPATH, index) == FALSE) {
                return FALSE;
            }
            strcpy(pLogonInfo->aCardName, p->data.aName);
            pLogonInfo->fBalance = p->data.fBalance;
			pLogonInfo->tLogon = p->data.tLastuse;// 记录上机信息

            printf("上机成功！卡号：%s，当前余额：%.2f元\n", pName, p->data.fBalance);
            return TRUE;
        }
        p = p->next;
		index++;//传到updateCard函数用来更新文件中的数据
    }
    printf("未找到卡片：%s\n", pName);
    return FALSE;
}

// 下机
int doSettle(const char* pName, const char* pPwd, SettleInfo* pSettleInfo) {
    if (pName == NULL || pPwd == NULL || pSettleInfo == NULL) return 0;

    IpCardNode p = cardList;
    int index = 0;
    while (p != NULL) {
        if ( strcmp(p->data.aName, pName) == 0) {
            if (strcmp(p->data.aPwd, pPwd) != 0) {
                printf("密码错误！\n");
                return 0;
            }
  
            if (p->data.nStatus != CARD_STATUS_USING) {
                printf("卡片未上机！\n");
                return 0;
            }

            time_t now = time(NULL);
            long seconds = (long)difftime(now, p->data.tLastuse);//计算两个时间点之间相差了多少秒
            if (seconds < 0) seconds = 0;

            int units = (int)(seconds / UNIT);
            if (seconds % UNIT != 0) units++;
            float amount = units * CHARGE;
			amount = (float)((int)(amount * 100 + 0.5)) / 100.0f;// 保留两位小数，四舍五入

            while (p->data.fBalance < amount) {
				float needMoney = amount - p->data.fBalance;// 计算差额
                float rechargeMoney = 0;

                printf("\n----------余额不足，无法下机----------\n");
                printf("本次需要：%.2f 元\n", amount);
                printf("当前余额：%.2f 元\n", p->data.fBalance);
                printf("差额：%.2f 元\n", needMoney);
                printf("请充值后再下机！\n");
                printf("----------------------------------------\n");

                // 输入充值金额
                printf("请输入充值金额（至少 %.2f 元）：", needMoney);
                if (scanf("%f", &rechargeMoney) != 1) {
                    while (getchar() != '\n');
                    printf("输入无效，请重新输入！\n");
                    continue;
                }//金额是数字
                while (getchar() != '\n');

                // 验证充值金额
                if (rechargeMoney <= 0) {
                    printf("充值金额必须大于0！\n");
                    continue;
                }

                if (rechargeMoney < needMoney) {
                    printf("充值金额不足 %.2f 元，无法下机！\n", needMoney);
                    continue;
                }

                // 检查余额上限
                if (p->data.fBalance + rechargeMoney > MAX_BALANCE) {
                    printf("充值后余额将超过上限 %.2f 元！\n", MAX_BALANCE);
                    printf("最多可充值：%.2f 元\n", MAX_BALANCE - p->data.fBalance);
                    continue;
                }

                // 执行充值
                p->data.fBalance += rechargeMoney;
                p->data.fBalance = (float)((int)(p->data.fBalance * 100)) / 100.0f;

                if (updateCard(&p->data, CARDPATH, index) == FALSE) {
                    printf("充值失败，请重试！\n");
                    return 0;
                }

                // 记录充值记录
                saveMoneyRecord(pName, 0, rechargeMoney);
                printf("\n充值成功！充值金额：%.2f 元，当前余额：%.2f 元\n", rechargeMoney, p->data.fBalance);
            }
            p->data.fBalance -= amount;
            p->data.fBalance = (float)((int)(p->data.fBalance * 100)) / 100.0f;
            p->data.fTotaluse += amount;
			p->data.nUseCount++;// 使用次数加1
            p->data.nStatus = CARD_STATUS_IDLE;

            if (updateCard(&p->data, CARDPATH, index) == FALSE) {
                return 0;
            }

            Billing billing = { 0 };
            strcpy(billing.aCardName, p->data.aName);
            billing.tStart = p->data.tLastuse;
            billing.tEnd = now;
            billing.fAmount = amount;
            billing.nStatus = 1;
            billing.nDel = 0;
            sprintf(billing.aDesc, "上机时长：%ld秒，计费单位：%d秒/%.2f元", seconds, UNIT, CHARGE);
			addBilling(billing);// 记录消费记录

            strcpy(pSettleInfo->aCardName, p->data.aName);
            pSettleInfo->fAmount = amount;
            pSettleInfo->tStart = p->data.tLastuse;
            pSettleInfo->tEnd = now;
			pSettleInfo->fBalance = p->data.fBalance;// 记录下机信息

            printf("下机成功！消费：%.2f元，剩余余额：%.2f元\n", amount, p->data.fBalance);
            return 1;
        }
        p = p->next;
        index++;
    }
    printf("未找到卡片：%s\n", pName);
    return 0;
}

// 充值
void doAddMoney() {
    char aName[32] = { 0 }, aPwd[32] = { 0 };
    float money = 0;

    printf("请输入卡号：");
    scanf("%31s", aName);
    while (getchar() != '\n');

    printf("请输入密码：");
    scanf("%31s", aPwd);
    while (getchar() != '\n');

    IpCardNode p = cardList;
    int index = 0;
    while (p != NULL) {
        if ( strcmp(p->data.aName, aName) == 0) {
            if (p->data.nDel == 1) {
                printf("卡片已注销，无法充值！\n");
                return;
            }
            if (strcmp(p->data.aPwd, aPwd) != 0) {
                printf("密码错误！\n");
                return;
            }

            printf("请输入充值金额：");
            if (scanf("%f", &money) != 1 || money <= 0) {
                while (getchar() != '\n');
                printf("金额无效\n");
                return;
            }
            while (getchar() != '\n');

            if (p->data.fBalance + money > MAX_BALANCE) {
                printf("充值后余额将超过上限%.2f元！\n", MAX_BALANCE);
                return;
            }

            p->data.fBalance += money;
			p->data.fBalance = (float)((int)(p->data.fBalance * 100)) / 100.0f;// 保留两位小数，四舍五入

            if (updateCard(&p->data, CARDPATH, index) == FALSE) {
                printf("充值失败！\n");
                return;
            }

            saveMoneyRecord(aName, 0, money);
            printf("充值成功！充值金额：%.2f元，当前余额：%.2f元\n", money, p->data.fBalance);
            return;
        }
        p = p->next;
        index++;
    }
    printf("未找到卡片：%s\n", aName);
}

// 退费
void doRefundMoney() {
    char aName[32] = { 0 }, aPwd[32] = { 0 };
    float money = 0;

    printf("请输入卡号：");
    scanf("%31s", aName);
    while (getchar() != '\n');

    printf("请输入密码：");
    scanf("%31s", aPwd);
    while (getchar() != '\n');

    IpCardNode p = cardList;
    int index = 0;
    while (p != NULL) {
        if (  strcmp(p->data.aName, aName) == 0) {
            if (p->data.nDel == 1) {
                printf("卡片已注销，无法退费！\n");
                return;
            }
            if (strcmp(p->data.aPwd, aPwd) != 0) {
                printf("密码错误！\n");
                return;
            }
            if (p->data.nStatus == CARD_STATUS_USING) {
                printf("卡片正在上机，无法退费！\n");
                return;
            }

            printf("当前余额：%.2f元，请输入退费金额：", p->data.fBalance);
            if (scanf("%f", &money) != 1 || money <= 0 || money > p->data.fBalance) {
                while (getchar() != '\n');
                printf("金额无效或超出余额\n");
                return;
            }
            while (getchar() != '\n');

            p->data.fBalance -= money;
            p->data.fBalance = (float)((int)(p->data.fBalance * 100)) / 100.0f;

            if (updateCard(&p->data, CARDPATH, index) == FALSE) {
                printf("退费失败！\n");
                return;
            }

            saveMoneyRecord(aName, 1, money);
            printf("退费成功！退费金额：%.2f元，剩余余额：%.2f元\n", money, p->data.fBalance);
            return;
        }
        p = p->next;
        index++;
    }
    printf("未找到卡片：%s\n", aName);
}

// 注销卡
int cancelCard(const char* pName, const char* pPwd) {
    if (pName == NULL || pPwd == NULL) return FALSE;

    IpCardNode p = cardList;
    int index = 0;
    while (p != NULL) {
        if ( strcmp(p->data.aName, pName) == 0) {
            if (strcmp(p->data.aPwd, pPwd) != 0) {
                printf("密码错误！\n");
                return FALSE;
            }
            if (p->data.nStatus == CARD_STATUS_USING) {
                printf("卡片正在使用中，无法注销！\n");
                return FALSE;
            }
            if (p->data.nDel == 1) {
                printf("卡片之前已经注销！╰(*°▽°*)╯\n");
              
                return FALSE;
            }

            p->data.nDel = 1;
            p->data.fBalance = 0;
            p->data.tCancel = time(NULL);
            printf("退费成功\n");
            if (updateCard(&p->data, CARDPATH, index) == FALSE) {
                return FALSE;
            }

            printf("卡片 %s 已成功注销！\n", pName);
            return TRUE;
        }
        p = p->next;
        index++;
    }
    printf("未找到卡片：%s\n", pName);
    return FALSE;
}

// 恢复注销卡
int restoreCard(const char* pName) {
    if (pName == NULL) return FALSE;

    IpCardNode p = cardList;
    int index = 0;
    while (p != NULL) {
        if (strcmp(p->data.aName, pName) == 0) {
            if (p->data.nDel == 0 ) {
                printf("卡片未注销，无需恢复！\n");
                return FALSE;
            }

            p->data.nStatus = CARD_STATUS_IDLE;
            p->data.tCancel = 0;

            if (updateCard(&p->data, CARDPATH, index) == FALSE) {
                return FALSE;
            }

            printf("卡片 %s 已成功恢复！\n", pName);
            return TRUE;
        }
        p = p->next;
        index++;
    }
    printf("未找到卡片：%s\n", pName);
    return FALSE;
}

