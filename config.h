#ifndef _CONFIG_H_
#define _CONFIG_H_
#include <reg52.h>

// ==========================================
// 硬件引脚配置 (V2.4 - LCD RW接地版)
// ==========================================

// 1. LCD1602 显示屏接口
// 数据口: P3.0 - P3.7
#define LCD_DATA_PORT P3    

// 控制线
// 注意：RW 引脚已物理接地，代码中不再定义 LCD_RW
sbit LCD_RS = P2^6;         
sbit LCD_EN = P2^7;         

// 2. 数码管 (6位) - 共阴极
#define DISP_DIGITS 6       
#define SEG_PORT    P0      // 段选口
#define DIG_PORT    P2      // 位选口

// 3. 矩阵键盘
#define KEY_PORT    P1      

// ==========================================
// 系统参数
// ==========================================
#define SYS_TICK_MS     10   
#define AVERAGE_WEIGHT  7    

#endif