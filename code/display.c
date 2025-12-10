#include "config.h"
#include "types.h"

// ?????? (??? Common Anode)
// 0: ~0x3F = 0xC0
u8 code SegCode[] = {
    0xC0, // 0
    0xF9, // 1
    0xA4, // 2
    0xB0, // 3
    0x99, // 4
    0x92, // 5
    0x82, // 6
    0xF8, // 7
    0x80, // 8
    0x90, // 9
    0xF7, // 10: _ (Underscore)
    0xFF, // 11: Blank
    0x8C, // 12: P 
    0xC7, // 13: L 
    0xC1, // 14: U 
    0xA1, // 15: d 
    0xC0, // 16: O 
    0xC6, // 17: C 
    0xAF, // 18: r 
    0x86, // 19: E 
    0x88, // 20: A 
    0x91, // 21: y (?? rEAdy)
    0x83  // 22: b (????? b1, b2)
};

u8 DisplayBuffer[8] = {11,11,11,11,11,11,11,11}; 
u8 DispPos = 0; 

// LCD ????
void LCD_Delay() {
    volatile u16 i = 200; 
    while(i--);
}

// ????
void LCD_WriteCmd(u8 cmd) {
    EA = 0; 
    LCD_RS = 0; LCD_RW = 0; LCD_EN = 0;
    SEG_PORT = cmd; 
    LCD_Delay();
    LCD_EN = 1; LCD_Delay(); LCD_EN = 0;
    EA = 1; 
}

// ????
void LCD_WriteData(u8 dat) {
    EA = 0; 
    LCD_RS = 1; LCD_RW = 0; LCD_EN = 0;
    SEG_PORT = dat;
    LCD_Delay();
    LCD_EN = 1; LCD_Delay(); LCD_EN = 0;
    EA = 1; 
}

void LCD_Init() {
    LCD_WriteCmd(0x38); 
    LCD_WriteCmd(0x0C); 
    LCD_WriteCmd(0x06); 
    LCD_WriteCmd(0x01); // ??
    { volatile u16 k = 2000; while(k--); }
}

void LCD_ShowStr(u8 x, u8 y, char *str) {
    u8 addr;
    if (y == 0) addr = 0x80 + x;
    else addr = 0xC0 + x;
    LCD_WriteCmd(addr);
    while(*str) {
        LCD_WriteData(*str++);
    }
}

// ???????
void Display_Scan() {
    DIG_PORT = 0x00; // ??
    SEG_PORT = SegCode[DisplayBuffer[DispPos]];
    DIG_PORT = (1 << DispPos); // ??
    DispPos++;
    if(DispPos >= 8) DispPos = 0;
}

void Display_SetNum(u8 pos, u8 num) {
    if(pos < 8) DisplayBuffer[pos] = num;
}