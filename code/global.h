#ifndef _GLOBALS_H_
#define _GLOBALS_H_

#include "types.h"

// --- ?? main.c ????? ---
extern SystemState_t State;
extern u8 sys_tick;

// --- ?? mmotor.c ????? ---
extern s8 current_floor;
extern Direction_t current_dir;
extern u8 Request_Car[];
extern u8 Request_Up[];
extern u8 Request_Down[];

// --- ?? display.c ??? ---
extern void Display_Scan();
extern void Display_SetNum(u8 pos, u8 num);
extern void LCD_Init();
extern void LCD_ShowStr(u8 x, u8 y, char *str);

// --- ?? mmotor.c ??? ---
extern void Motor_AddRequest(s8 floor, Direction_t dir);
extern void Motor_Logic_Scan();

// --- ???????? ---
void Auth_Process(u8 key);
void Setup_Process(u8 key);
void Run_Process(u8 key);
void Door_Process(u8 key);

// ??????
void Clear_Disp(u8 start);

#endif