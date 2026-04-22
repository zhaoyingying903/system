#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "model.h"
#include "golbal.h"
#include "tool.h"
#include "cardservice.h"
#include "billing.service.h"

int main() {
    initCardList();//从 data/card.txt 文件中读取所有卡片，并在内存中构建一个链表 (cardList)
    int choice = -1;
    do {
        showMainMenu();  // 显示主菜单

		if (scanf("%d", &choice) != 1) //确保输入是数字
        {
            while (getchar() != '\n');
            printf("输入错误，请重新输入(っ °Д °;)っ！！！\n");
            continue;
        }
        while (getchar() != '\n');
        switch (choice) {
        case 1:
            addCardFunc(); 
            break;        // 1. 添加卡
        case 2: 
            queryCardFunc();
            break;      // 2. 查询卡
        case 3: 
            cancelCardFunc();
            break;     // 3. 注销卡
        case 4: 
            logonFunc();
            break;          // 4. 上机
        case 5: 
            settleFunc(); 
            break;         // 5. 下机
        case 6:
            addMoneyFunc(); 
            break;       // 6. 充值
        case 7: 
            refundMoneyFunc();
            break;    // 7. 退费
        case 8: 
            queryStatFunc();
            break;      // 8. 查询统计
        case 0:                              // 0. 退出系统
            printf("\n---------退出系统 ---------\n");
            releaseCardList();
            printf("感谢使用，亲亲再见！(*^_^*)\n");
            break;
        default:
            printf("不在规定数字中，宝宝（---ಥ_ಥ---）请重新选择！\n");
        }
    } while (choice != 0);

    return 0;
}