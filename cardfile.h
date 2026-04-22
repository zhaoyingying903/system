#pragma once
#pragma once                    
#ifndef CARD_FILE_H             
#define CARD_FILE_H             

#include "model.h"               

int saveCard(const Card* pCard, const char* pPath);// 保存卡片到文件（追加模式）
int readCard(Card* pCard, const char* pPath);// 从文件读取所有卡片
Card parseCard(char* pBuf);// 解析一行文本为Card结构体
int getCardCount(const char* pPath);// 获取卡片数量
int updateCard(const Card* pCard, const char* pPath, int nIndex);// 更新指定索引的卡片
int getCardsByTimeRange(time_t tStart, time_t tEnd, char** pCardNames, int maxCount);// 按时间范围查询卡号

#endif