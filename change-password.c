#include "config.h"
#include "global.h"

// ?? C206/C267 ??: ????????
extern void Software_Delay(u16 ms);

// ????
static u8 pwd_step = 0; 
// ?? idata ????
static u8 idata new_pwd_buf[6];
static u8 idata confirm_pwd_buf[6];
static u8 input_idx = 0;

void Password_Change_Process(u8 key) {
    u8 i;
    u8 match;

    if (input_idx == 0) {
        if (pwd_step == 0) {
            LCD_ShowStr(0, 0, "NEW PASSWD    ");
            LCD_ShowStr(0, 1, "INPUT:        ");
        } else {
            LCD_ShowStr(0, 0, "CONFIRM PWD   ");
            LCD_ShowStr(0, 1, "AGAIN:        ");
        }
    }

    Display_SetNum(0, 12); // P
    Display_SetNum(1, 23); // -
    Display_SetNum(2, 17); // C
    Display_SetNum(3, 11); 
    Display_SetNum(4, input_idx); 
    
    if (input_idx > 0) {
        if (pwd_step == 0) Display_SetNum(5, new_pwd_buf[input_idx-1]);
        else Display_SetNum(5, confirm_pwd_buf[input_idx-1]);
    } else {
        Display_SetNum(5, 11);
    }

    if (key != 0xFF && key < 10) {
        if (pwd_step == 0) {
            new_pwd_buf[input_idx++] = key;
            if (input_idx >= 6) {
                pwd_step = 1;
                input_idx = 0;
                Software_Delay(500);
            }
        } else {
            confirm_pwd_buf[input_idx++] = key;
            if (input_idx >= 6) {
                match = 1;
                for (i = 0; i < 6; i++) {
                    if (new_pwd_buf[i] != confirm_pwd_buf[i]) match = 0;
                }

                if (match) {
                    for (i = 0; i < 6; i++) {
                        Config.password[i] = new_pwd_buf[i];
                    }
                    LCD_ShowStr(0, 0, "SUCCESS!      ");
                    LCD_ShowStr(0, 1, "PWD CHANGED   ");
                    Software_Delay(2000);
                    State = STATE_SETUP;
                    pwd_step = 0;
                    input_idx = 0;
                } else {
                    LCD_ShowStr(0, 0, "MISMATCH!     ");
                    LCD_ShowStr(0, 1, "RETRY...      ");
                    Software_Delay(2000);
                    pwd_step = 0;
                    input_idx = 0;
                }
            }
        }
    }
    
    if (key == 0x0F) {
        State = STATE_SETUP;
        pwd_step = 0;
        input_idx = 0;
    }
}