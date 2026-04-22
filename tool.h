#pragma once
#pragma once                      
#ifndef TOOL_H                    
#define TOOL_H                    

#include <time.h>                 


void timeToString(time_t t, char* pBuf);// 将time_t转换为struct tm
time_t stringToTime(char* pTime);// 将字符串转换为time_t时间戳
int validateCardNo(const char* pCardNo);// 验证卡号格式是否合法
int validatePassword(const char* pPwd);// 验证密码格式是否合法
void getCurrentTimeStr(char* pBuf);// 获取当前时间字符串
void getYearMonth(time_t t, int* pYear, int* pMonth);// time_t中提取年份和月份
int isInMonth(time_t t, int year, int month); // 判断指定时间是否在给定的年月内

#endif