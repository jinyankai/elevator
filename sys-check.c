#include "config.h"
#include "global.h"

void Check_Delay(u16 count) {
    while(count--);
}

void System_Self_Test(void) {
    u8 i;

    // 1. LCD ??
    LCD_ShowStr(0, 0, "SYSTEM CHECK...");
    LCD_ShowStr(0, 1, "WAITING...    ");

    // 2. ??????? (0-9 ????)
    // ????????????????
    for(i = 0; i <= 9; i++) {
        // ??????????? i
        Display_SetNum(0, i);
        Display_SetNum(1, i); 
        Display_SetNum(2, i); 
        Display_SetNum(3, i); 
        Display_SetNum(4, i); 
        Display_SetNum(5, i);
        
        // ????
        {
            u16 k = 10000; 
            while(k--) Check_Delay(1); 
        }
    }
    
    // ????
    for(i=0; i<6; i++) Display_SetNum(i, 11); // 11=Blank

    // 3. ??
    LCD_ShowStr(0, 1, "CHECK OK      ");
    Check_Delay(20000);
    // ????????
    LCD_ShowStr(0, 0, "              ");
    LCD_ShowStr(0, 1, "              ");
}