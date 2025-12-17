#include "config.h"
#include "global.h"

// 移动 Config 到 idata
SystemConfig_t idata Config = {10, 80, 0, 0, 0, 10, {1,2,3,4,5,6}}; 

// 移动输入缓存到 idata
static u8 idata auth_input[6];
static u8 auth_idx = 0;
static u8 auth_attempts = 3;

static u8 setup_step = 0;   
static u16 setup_val = 0;   
static u8 last_setup_step = 0xFF; 

void Software_Delay(u16 ms) {
    volatile u16 i, j; 
    for(i=0; i<ms; i++) for(j=0; j<110; j++); 
}

void Local_Clear_Disp(u8 start_pos) {
    u8 k;
    for(k=start_pos; k<DISP_DIGITS; k++) Display_SetNum(k, 11);
}

void Show_Val(u16 val, u8 start_pos) {
    u8 d0, d1;
    if (start_pos >= DISP_DIGITS) return;
    d0 = val % 10;
    d1 = (val / 10) % 10;
    if(val >= 10) Display_SetNum(start_pos, d1); else Display_SetNum(start_pos, 11);
    if(start_pos + 1 < DISP_DIGITS) Display_SetNum(start_pos+1, d0);
}

void Auth_Process(u8 key) {
    u8 i, match;
    Display_SetNum(0, 12); Display_SetNum(1, 23); Display_SetNum(2, 11); 
    Display_SetNum(3, 11); Display_SetNum(4, auth_idx); Display_SetNum(5, 11); 

    if(key != 0xFF && key < 10) {
        auth_input[auth_idx++] = key;
        if(auth_idx >= 6) {
            match = 1;
            for(i=0; i<6; i++) if(auth_input[i] != Config.password[i]) match = 0;
            if(match) {
                Display_SetNum(0, 12); Display_SetNum(1, 20); Display_SetNum(2, 24); Display_SetNum(3, 24); 
                Local_Clear_Disp(4);
                LCD_ShowStr(0, 0, "PASS      "); 
                Software_Delay(1000); 
                State = STATE_SETUP; 
                auth_idx = 0; setup_step = 0; last_setup_step = 0xFF; 
            } else {
                auth_attempts--;
                Display_SetNum(0, 19); Display_SetNum(1, 18); Display_SetNum(2, 18); 
                Display_SetNum(3, 23); Display_SetNum(4, auth_attempts); Local_Clear_Disp(5);
                LCD_ShowStr(0, 0, "ERR       "); 
                Software_Delay(1000); 
                auth_idx = 0;        
                if(auth_attempts == 0) { LCD_ShowStr(0, 0, "LOCKED    "); while(1); }
            }
        }
    }
}

void Setup_Process(u8 key) {
    u16 limit; 

    if (setup_step != last_setup_step) {
        Local_Clear_Disp(0);
        Display_SetNum(0, 24); // S
        Display_SetNum(1, setup_step); 
        Display_SetNum(2, 11); 
        
        if (setup_step == 0) { LCD_ShowStr(0, 0, "SETUP     "); LCD_ShowStr(0, 1, "E:SET F:GO"); }
        else if (setup_step == 1) { LCD_ShowStr(0, 0, "MAX PAX   "); }
        else if (setup_step == 2) { LCD_ShowStr(0, 0, "MAX LOAD  "); }
        else if (setup_step == 3) { LCD_ShowStr(0, 0, "LOGIC MODE"); }
        else if (setup_step == 4) { LCD_ShowStr(0, 0, "RUN SPEED "); }
        else if (setup_step == 5) { LCD_ShowStr(0, 0, "DOOR SPEED"); }
        else if (setup_step == 6) { LCD_ShowStr(0, 0, "MAX FLOOR "); }
        else if (setup_step == 7) { LCD_ShowStr(0, 0, "CHANGE PWD"); LCD_ShowStr(0, 1, "0:NO 1:YES"); }
        
        last_setup_step = setup_step; 
        setup_val = 0; 
    }

    if (setup_step > 0) Show_Val(setup_val, 4);

    if (setup_step == 0) {
        if(key == 0x0E) { setup_step = 1; } 
        else if (key == 0x0F) goto TO_RUN;
    }
    else if (setup_step >= 1 && setup_step <= 7) {
        limit = 99;
        if(setup_step == 2) limit = 1000; 
        if(setup_step == 7) limit = 2; 
        
        if(key < 10) setup_val = (setup_val * 10 + key) % limit; 
        else if(key == 0x0E) { 
            if(setup_step == 1) Config.max_passengers = (u8)setup_val;
            else if(setup_step == 2) Config.max_weight = setup_val;
            else if(setup_step == 3) Config.logic_mode = (u8)setup_val;
            else if(setup_step == 4) Config.speed_level = (u8)setup_val;
            else if(setup_step == 5) Config.door_speed = (u8)setup_val;
            else if(setup_step == 6) Config.max_floor = (u8)setup_val;
            else if(setup_step == 7) {
                if (setup_val == 1) {
                    State = STATE_PWD_CHANGE; 
                    return; 
                }
                goto TO_RUN; 
            }
            setup_step++;
        }
    }
    return;

TO_RUN:
    LCD_ShowStr(0, 0, "READY...  ");
    Software_Delay(1000);
    current_floor = 2; 
    State = STATE_IDLE;
    setup_step = 0;
    Local_Clear_Disp(0);
}