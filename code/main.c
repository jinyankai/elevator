#include "config.h"
#include "global.h"

extern u8 Key_Scan();

// ??????
SystemState_t State = STATE_AUTH;
u8 sys_tick = 0;

// ??????
void Timer0_Init() {
    TMOD |= 0x01;
    TH0 = (65536 - 1000) >> 8; 
    TL0 = (65536 - 1000) & 0xFF;
    ET0 = 1; EA = 1; TR0 = 1;
}

// ?????
void Timer0_ISR() interrupt 1 {
    static u8 tick_cnt = 0;
    TH0 = (65536 - 1000) >> 8; 
    TL0 = (65536 - 1000) & 0xFF;
    Display_Scan(); 
    tick_cnt++;
    if(tick_cnt >= 10) { 
        tick_cnt = 0;
        sys_tick++; 
    }
}

void main() {
    u8 key = 0xFF;  // ??????????
    u8 raw_key;     // ????????
    
    static u8 key_locked = 0;      
    static u8 key_rel_cnt = 0; 

    LCD_Init();
    LCD_ShowStr(0, 0, "BOOT..."); 
    Timer0_Init();
    
    while(1) {
        // --- ??????????? ---
        if(sys_tick % 5 == 0) {
            raw_key = Key_Scan(); // ??????

            if (raw_key != 0xFF) {
                // ????????
                key_rel_cnt = 0; 
                
                if (key_locked == 0) {
                    key_locked = 1; // ????
                    key = raw_key;  // ??????
                } else {
                    key = 0xFF;     // ????
                }
            } else {
                // ??????
                key = 0xFF;
                // ????:?? 3 ???????
                if (key_locked == 1) {
                    if (++key_rel_cnt >= 3) {
                        key_locked = 0; 
                        key_rel_cnt = 0;
                    }
                }
            }
        } else {
            key = 0xFF; 
        }

        // --- ????? ---
        switch(State) {
            case STATE_AUTH:
                Auth_Process(key);
                break;

            case STATE_SETUP:
                Setup_Process(key);
                break;

            case STATE_IDLE:
            case STATE_RUN:
                Run_Process(key);
                break;

            case STATE_DOOR:
                Door_Process(key);
                break;
        }
        
        // ??????????
        { u16 d = 1000; while(d--); }
    }
}