#ifndef _GLOBALS_H_
#define _GLOBALS_H_

#include "types.h"

// --- Global Variables ---
extern SystemState_t State;
// 将 Config 移入 idata 区以节省 data 区空间
extern SystemConfig_t idata Config; 
extern u8 sys_tick;
extern u8 current_passengers; 
extern u16 current_total_weight; 

// --- Motor/Floor ---
extern s8 current_floor;
extern Direction_t current_dir;
// 将大数组移入 idata 区
extern u8 idata Request_Car[];
extern u8 idata Request_Up[];
extern u8 idata Request_Down[];

// --- Functions ---
extern void Display_Scan();
extern void Display_SetNum(u8 pos, u8 num);
extern void LCD_Init();
extern void LCD_ShowStr(u8 x, u8 y, char *str);
extern void LCD_ShowInt(u8 x, u8 y, u16 num);

extern void Motor_AddRequest(s8 floor, Direction_t dir);
extern void Motor_Logic_Scan();

// --- Process Functions ---
void Auth_Process(u8 key);
void Setup_Process(u8 key);
void Run_Process(u8 key);
void Door_Process(u8 key);
void Emergency_Process(u8 key);
void PowerFail_Process();

// --- 新增功能函数 ---
void System_Self_Test(void);         
void Password_Change_Process(u8 key); 
void Software_Delay(u16 ms);         

// Helpers
void Clear_Disp(u8 start);

#endif