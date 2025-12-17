#include "config.h"
#include "global.h"

extern u8 Key_Scan();

// 全局变量定义
SystemState_t State = STATE_AUTH;
u8 sys_tick = 0;

void Timer0_Init() {
    TMOD |= 0x01;
    TH0 = (65536 - 1000) >> 8; 
    TL0 = (65536 - 1000) & 0xFF;
    ET0 = 1; EA = 1; TR0 = 1;
}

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
    u8 key = 0xFF;  
    u8 raw_key;     
    static u8 key_locked = 0;      
    static u8 key_rel_cnt = 0; 
    
    // ==========================================================
    // 【调试代码开始】上电直接强行点亮数码管 (共阴极)
    // ==========================================================
    // 目的：验证 P0 口是否有上拉电阻，数码管是否共阴
    
    // 1. 选中第1位数码管
    // P2 口控制位选，低电平有效。
    // 这里给 1111 1110 (0xFE)，选中 P2.0 接的那一位
    // 同时保持 P2.6/P2.7 (LCD控制线) 为高电平，避免干扰
    DIG_PORT = 0xFE; 

    // 2. 让所有段全亮 (显示 '8.')
    // 共阴极：P0 输出高电平点亮。
    SEG_PORT = 0xFF; 
    
    // 3. 死延时 1秒，让你有时间看到它亮
    { 
        volatile unsigned int i, j;
        for(i=0; i<1000; i++) for(j=0; j<110; j++);
    }
    // ==========================================================
    // 【调试代码结束】如果上电瞬间看不到 '8'，请检查硬件连线
    // ==========================================================

    LCD_Init();
    Timer0_Init();
    
    // 系统上电自检
    System_Self_Test();
    LCD_ShowStr(0, 0, "BOOT...   ");
    
    while(1) {
        if(sys_tick % 5 == 0) {
            raw_key = Key_Scan(); 
            if (raw_key != 0xFF) {
                key_rel_cnt = 0; 
                if (key_locked == 0) {
                    key_locked = 1; 
                    key = raw_key;  
                } else {
                    key = 0xFF;     
                }
            } else {
                key = 0xFF;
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
            case STATE_OVERLOAD:
                Door_Process(key);
                break;
            case STATE_EMERGENCY:
                Emergency_Process(key);
                break;
            case STATE_POWER_FAIL:
                PowerFail_Process();
                break;
            case STATE_PWD_CHANGE:
                Password_Change_Process(key);
                break;
        }
        
        { u16 d = 1000; while(d--); }
    }
}