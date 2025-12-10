#include "config.h"
#include "global.h"

// ????
static u8 auth_input[6];
static u8 auth_idx = 0;
static u8 const sys_password[6] = {1, 2, 3, 4, 5, 6}; 
static u8 auth_attempts = 3;

// --- ???????? ---
static u8 setup_step = 0;   
static u16 setup_val = 0;   
static u8 last_setup_step = 0xFF; 

// ????
void Software_Delay(u16 ms) {
    volatile u16 i, j; 
    for(i=0; i<ms; i++) {
        for(j=0; j<110; j++); 
    }
}

// ????:???????????
void Local_Clear_Disp(u8 start_pos) {
    u8 k;
    for(k=start_pos; k<8; k++) Display_SetNum(k, 11); // 11=Blank
}

// ??:????
void Show_Val(u16 val, u8 start_pos) {
    u8 d0, d1, d2;
    d0 = val % 10;
    d1 = (val / 10) % 10;
    d2 = (val / 100) % 10;
    
    if(val >= 100) Display_SetNum(start_pos, d2);
    else Display_SetNum(start_pos, 11); 
    
    if(val >= 10) Display_SetNum(start_pos+1, d1);
    else Display_SetNum(start_pos+1, 11);
    
    Display_SetNum(start_pos+2, d0);
}

void Auth_Process(u8 key) {
    u8 i;
    
    Display_SetNum(0, 12); // P
    for(i=1; i<7; i++) {
        if(i <= auth_idx) Display_SetNum(i, 8); 
        else Display_SetNum(i, 10); 
    }
    Display_SetNum(7, auth_attempts); 

    if(key != 0xFF && key < 10) {
        auth_input[auth_idx] = key;
        auth_idx++; 
        Display_SetNum(auth_idx, 8); 
        
        if(auth_idx >= 6) {
            u8 match = 1;
            for(i=0; i<6; i++) {
                if(auth_input[i] != sys_password[i]) match = 0;
            }
            
            if(match) {
                // --- ???? ---
                Display_SetNum(0, 12); Display_SetNum(1, 20); Display_SetNum(2, 5); Display_SetNum(3, 5);
                Local_Clear_Disp(4);   
                LCD_ShowStr(0, 0, "PASS  "); 
                Software_Delay(1500); 
                Local_Clear_Disp(0);
                
                State = STATE_SETUP; 
                auth_idx = 0; 
                setup_step = 0;
                last_setup_step = 0xFF; 
            } else {
                // --- ???? ---
                auth_attempts--;
                Display_SetNum(0, 19); Display_SetNum(1, 18); Display_SetNum(2, 18);
                Local_Clear_Disp(3);
                LCD_ShowStr(0, 0, "ERR   "); 
                Software_Delay(1000); 
                auth_idx = 0;        
                LCD_ShowStr(0, 0, "AGAIN "); 
                Software_Delay(500); 
                LCD_ShowStr(0, 0, "BOOT.."); 
                if(auth_attempts == 0) {
                    LCD_ShowStr(0, 0, "LOCKED");
                    while(1); 
                }
            }
        }
    }
}

void Setup_Process(u8 key) {
    if (setup_step != last_setup_step) {
        if (setup_step == 0) { LCD_ShowStr(0, 0, "SETUP   "); LCD_ShowStr(0, 1, "E:SET F:GO"); }
        else if (setup_step == 1) { LCD_ShowStr(0, 0, "MAX PAX "); LCD_ShowStr(0, 1, "NUM:    "); }
        else if (setup_step == 2) { LCD_ShowStr(0, 0, "MAX LOAD"); LCD_ShowStr(0, 1, "x10KG:  "); }
        else if (setup_step == 3) { LCD_ShowStr(0, 0, "LOGIC   "); LCD_ShowStr(0, 1, "0:FIFO 1:SCAN"); }
        last_setup_step = setup_step; 
    }

    if (setup_step == 0) {
        Display_SetNum(0, 5); Display_SetNum(1, 19); Display_SetNum(2, 10); Display_SetNum(3, 14); Display_SetNum(4, 12);
        Local_Clear_Disp(5);   
        if(key == 0x0E) { setup_step = 1; setup_val = 0; } 
        else if (key == 0x0F) goto TO_RUN;
    }
    else if (setup_step == 1) {
        Display_SetNum(0, 12); Display_SetNum(1, 10);
        Show_Val(setup_val, 2); Local_Clear_Disp(5); 
        if(key < 10) setup_val = (setup_val * 10 + key) % 100; 
        else if(key == 0x0E) { setup_step = 2; setup_val = 0; }
    }
    else if (setup_step == 2) {
        Display_SetNum(0, 18); Display_SetNum(1, 13);
        Show_Val(setup_val, 2); Local_Clear_Disp(5);
        if(key < 10) setup_val = (setup_val * 10 + key) % 1000; 
        else if(key == 0x0E) { setup_step = 3; setup_val = 0; }
    }
    else if (setup_step == 3) {
        Display_SetNum(0, 15); Display_SetNum(1, 10);
        Show_Val(setup_val, 2); Local_Clear_Disp(5);
        if(key < 2) setup_val = key;
        else if(key == 0x0E) { LCD_ShowStr(0, 0, "DONE    "); Software_Delay(1000); goto TO_RUN; }
    }
    return;

TO_RUN:
    // 1. ?? rEAdy
    Display_SetNum(0, 18); // r
    Display_SetNum(1, 19); // E
    Display_SetNum(2, 20); // A
    Display_SetNum(3, 15); // d
    Display_SetNum(4, 21); // y
    Local_Clear_Disp(5);
    Software_Delay(1000); // ??1?

    // 2. ???????? 1? (Index 2)
    current_floor = 2; 

    // 3. ??????
    State = STATE_IDLE;
    LCD_ShowStr(0, 0, "READY   ");
    LCD_ShowStr(0, 1, "1F      "); // ????? 1F
    setup_step = 0;
    Local_Clear_Disp(0);
}