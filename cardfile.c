#define _CRT_SECURE_NO_WARNINGS
#include "cardfile.h"
#include "model.h"
#include "golbal.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define CARDCHARNUM 1024          // 读取行缓冲大小

// 保存卡片到文件
int saveCard(const Card* pCard, const char* pPath) {
    FILE* fp = NULL;
    if (pCard == NULL || pPath == NULL) return FALSE;

	fp = fopen(pPath, "a");       // 追加模式打开文件
    if (fp == NULL) {
        fp = fopen(pPath, "w");   // 创建新文件
    }
    if (fp == NULL) {
        printf("文件打开失败\n");
        return FALSE;
    }

    // 格式：卡号##密码##状态##开卡时间##有效期##累计消费##最后使用时间##使用次数##余额##删除标记##注销时间
    fprintf(fp, "%s##%s##%d##%ld##%ld##%.2f##%ld##%d##%.2f##%d##%ld\n", pCard->aName, pCard->aPwd, pCard->nStatus, (long)pCard->tStart,(long)pCard->tEnd, pCard->fTotaluse, (long)pCard->tLastuse,pCard->nUseCount, pCard->fBalance, pCard->nDel, (long)pCard->tCancel);// 写入文件
    fclose(fp);
    return TRUE;
}

// 从文件读取所有卡片
int readCard(Card* pCard, const char* pPath) {
    FILE* fp = NULL;
    char aBuf[CARDCHARNUM] = { 0 };
    int nIndex = 0;

    if (pCard == NULL || pPath == NULL) return FALSE;
    fp = fopen(pPath, "r");
    if (fp == NULL) return FALSE;

	while (fgets(aBuf, CARDCHARNUM, fp) != NULL) // 逐行读取文件
    {
        if (strlen(aBuf) > 0) {
			aBuf[strcspn(aBuf, "\n")] = '\0';// 去掉行末换行符
			pCard[nIndex] = parseCard(aBuf);// 解析文本行并存入数组
			nIndex++;
		}// 读取每行文本，解析为Card结构体，存入数组
        memset(aBuf, 0, CARDCHARNUM);//清空缓冲区，把一段内存全部设置成0,防止上一次读取的内容残留
    }
    fclose(fp);
    return TRUE;
}

// 解析一行文本为Card结构体
Card parseCard(char* pBuf) {
    Card card = { 0 };
    const char* delima = "##";
    char flag[15][64] = { 0 };
    int Index = 0;
    char* str = NULL;

	str = strtok(pBuf, delima);// 使用分隔符 "##" 分割字符串
    while (str != NULL && Index < 15) {
		strncpy(flag[Index], str, sizeof(flag[Index]) - 1);// 将分割出的字符串复制到 flag 数组
        flag[Index][sizeof(flag[Index]) - 1] = '\0';
        Index++;
		str = strtok(NULL, delima);// 继续分割剩余的字符串
    }

    if (Index >= 9) {
		strncpy(card.aName, flag[0], sizeof(card.aName) - 1);
        strncpy(card.aPwd, flag[1], sizeof(card.aPwd) - 1);
		card.nStatus = atoi(flag[2]);// 将字符串转换为整数
		card.tStart = (time_t)atol(flag[3]);// 将字符串转换为长整数，再转换为 time_t 类型
        card.tEnd = (time_t)atol(flag[4]);
		card.fTotaluse = (float)atof(flag[5]);// 将字符串转换为浮点数
        card.tLastuse = (time_t)atol(flag[6]);
        card.nUseCount = atoi(flag[7]);
        card.fBalance = (float)atof(flag[8]);
		card.nDel = (Index > 9) ? atoi(flag[9]) : 0;// 删除标记：如果存在第10个字段，转换为整数，否则默认为0
		card.tCancel = (Index > 10) ? (time_t)atol(flag[10]) : 0;// 注销时间：如果存在第11个字段，转换为 time_t 类型，否则默认为0
    }
    return card;
}

// 获取卡片数量
int getCardCount(const char* pPath) {
    FILE* fp = NULL;
    char aBuf[CARDCHARNUM] = { 0 };
    int nCount = 0;
    if (pPath == NULL) return 0;
    fp = fopen(pPath, "r");
    if (fp == NULL) return 0;

    while (fgets(aBuf, CARDCHARNUM, fp) != NULL) {
        if (strlen(aBuf) > 0) {
            nCount++;
		}// 逐行读取文件，如果行不为空，计数加1
        memset(aBuf, 0, CARDCHARNUM);
    }
    fclose(fp);
    return nCount;
}

// 更新指定索引的卡片
int updateCard(const Card* pCard, const char* pPath, int nIndex) {
    if (pCard == NULL || pPath == NULL || nIndex < 0) return FALSE;

    int total = getCardCount(pPath);
    if (nIndex >= total) return FALSE;

    Card* allCards = (Card*)malloc(total * sizeof(Card));
    if (allCards == NULL) return FALSE;

    if (FALSE == readCard(allCards, pPath)) {
        free(allCards);
        return FALSE;
    }

	allCards[nIndex] = *pCard;// 更新指定索引的卡片数据

    FILE* fp = fopen(pPath, "w");
    if (fp == NULL) {
        free(allCards);
        return FALSE;
    }

    for (int i = 0; i < total; i++) {
		fprintf(fp, "%s##%s##%d##%ld##%ld##%.2f##%ld##%d##%.2f##%d##%ld\n", allCards[i].aName, allCards[i].aPwd, allCards[i].nStatus, (long)allCards[i].tStart, (long)allCards[i].tEnd, allCards[i].fTotaluse, (long)allCards[i].tLastuse, allCards[i].nUseCount, allCards[i].fBalance, allCards[i].nDel, (long)allCards[i].tCancel);// 将所有卡片数据重新写入文件，覆盖原有内容
    }
    fclose(fp);
    free(allCards);
    return TRUE;
}

// 按时间范围查询卡号
int getCardsByTimeRange(time_t tStart, time_t tEnd, char** pCardNames, int maxCount) {
    int total = getCardCount(CARDPATH);
    if (total <= 0) return 0;

    Card* all = (Card*)malloc(sizeof(Card) * total);
    if (all == NULL) return 0;

    if (!readCard(all, CARDPATH)) {
        free(all);
        return 0;
    }

    int found = 0;
    for (int i = 0; i < total && found < maxCount; i++) {
        if (all[i].nDel == 0 && all[i].tStart >= tStart && all[i].tStart <= tEnd) {
			strcpy(pCardNames[found], all[i].aName);// 将符合条件的卡号复制到结果数组
            found++;
        }
    }
    free(all);
    return found;
}