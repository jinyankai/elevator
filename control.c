#include "config.h"
#include "global.h"

static u8 move_timer = 0;
static u16 door_timer = 0; 
static u8 run_locked = 0;
static Direction_t last_lcd_dir = DIR_STOP; 
static u8 lcd_idle_flag = 0;
static u8 ext_input_mode = 0; 
static s8 ext_req_floor = -1;

u8 current_passengers = 0;
u16 current_total_weight = 0; 

u8 Get_Move_Limit() {
    if (Config.logic_mode == MODE_PEAK_UP || Config.logic_mode == MODE_PEAK_DOWN) return 60; 
    return (Config.speed_level == 1) ? 60 : 100;
}

u16 Get_Door_Wait_Limit() {
    if (Config.logic_mode == MODE_PEAK_UP || Config.logic_mode == MODE_PEAK_DOWN) return 300; 
    return (Config.door_speed == 1) ? 300 : 500;
}

s8 Get_Target_Floor() {
    s8 i;
    if(current_dir == DIR_UP) {
        for(i = current_floor + 1; i <= Config.max_floor; i++) 
            if(Request_Car[i] || Request_Up[i] || Request_Down[i]) return i;
    } else if(current_dir == DIR_DOWN) {
        for(i = current_floor - 1; i >= 0; i--) 
            if(Request_Car[i] || Request_Up[i] || Request_Down[i]) return i;
    }
    return current_floor;
}

void Clear_Disp(u8 start) {
    u8 k;
    for(k=start; k<DISP_DIGITS; k++) Display_SetNum(k, 11); 
}

void Show_Floor_2Digit(u8 pos, s8 floor_idx) {
    s8 safe_floor = floor_idx;
    if(safe_floor < 0) safe_floor = 0;
    if(safe_floor > 10) safe_floor = 10;
    
    if(safe_floor < 2) { 
        Display_SetNum(pos, 22);   
        Display_SetNum(pos+1, 2 - safe_floor); 
    } else { 
        Display_SetNum(pos, 11); 
        Display_SetNum(pos+1, safe_floor - 1); 
    }
}

u8 Check_Arrival() {
    if(Request_Car[current_floor]) return 1;
    if(current_dir == DIR_UP && Request_Up[current_floor]) return 1;
    if(current_dir == DIR_DOWN && Request_Down[current_floor]) return 1;
    if(Request_Down[current_floor] && current_dir == DIR_UP) return 1; 
    if(Request_Up[current_floor] && current_dir == DIR_DOWN) return 1;
    return 0;
}

void Run_Process(u8 key) {
    s8 target_floor;
    s8 req_idx = -1; 
    
    Motor_Logic_Scan(); 

    if (ext_input_mode == 0) {
        if (key == 0x0A) { State = STATE_EMERGENCY; LCD_ShowStr(0, 0, "EMERGENCY!"); return; }
        if (key == 0x0B) { State = STATE_POWER_FAIL; LCD_ShowStr(0, 0, "POWER FAIL"); return; }
        
        if(key == 0x0E) { 
            ext_input_mode = 1; 
            LCD_ShowStr(0, 1, "EXT CALL: _     "); 
        } 
        else if(key != 0xFF && key < 10) { 
            if(!run_locked) {
                run_locked = 1;
                if(key >= 1 && key <= 8) req_idx = key + 1;
                else if(key == 0) req_idx = 1;
                else if(key == 9) req_idx = 0;
                if(req_idx != -1) Motor_AddRequest(req_idx, DIR_STOP);
            }
        } else run_locked = 0;
    } 
    else if (ext_input_mode == 1) {
        if(key != 0xFF && key < 10) {
            if(!run_locked) {
                run_locked = 1;
                if(key >= 1 && key <= 8) ext_req_floor = key + 1;
                else if(key == 0) ext_req_floor = 1;
                else if(key == 9) ext_req_floor = 0;
                LCD_ShowStr(0, 1, "DIR: A:UP B:DN  "); 
                ext_input_mode = 2;
            }
        } else run_locked = 0;
    }
    else if (ext_input_mode == 2) {
        if(key != 0xFF) {
            if(!run_locked) {
                run_locked = 1;
                if (key == 0x0A) { 
                    Motor_AddRequest(ext_req_floor, DIR_UP);
                    ext_input_mode = 0; lcd_idle_flag = 0;
                }
                else if (key == 0x0B) { 
                    Motor_AddRequest(ext_req_floor, DIR_DOWN);
                    ext_input_mode = 0; lcd_idle_flag = 0;
                }
                else if (key == 0x0F) {
                    ext_input_mode = 0; lcd_idle_flag = 0;
                }
            }
        } else run_locked = 0;
    }

    if(current_dir != DIR_STOP) {
        State = STATE_RUN;
        // LED_PORT = 0x00; // Removed

        if(current_dir == DIR_UP) Display_SetNum(0, 14); 
        else Display_SetNum(0, 15); 
        
        Show_Floor_2Digit(1, current_floor);
        Display_SetNum(3, 23); 
        target_floor = Get_Target_Floor();
        Show_Floor_2Digit(4, target_floor);

        if(current_dir != last_lcd_dir) {
            LCD_ShowStr(0, 0, (current_dir == DIR_UP) ? "UP...     " : "DOWN..    ");
            last_lcd_dir = current_dir;
        }

        if(++move_timer >= Get_Move_Limit()) { 
            move_timer = 0;
            if(current_dir == DIR_UP) current_floor++;
            else current_floor--;
            
            if(Check_Arrival()) {
                State = STATE_DOOR;
                door_timer = 0;
                last_lcd_dir = DIR_STOP; 
                ext_input_mode = 0; 
            }
        }
    } else {
        State = STATE_IDLE;
        last_lcd_dir = DIR_STOP;
        
        Display_SetNum(0, 1);  
        Display_SetNum(1, 15); 
        Display_SetNum(2, 13); 
        Display_SetNum(3, 19); 
        Display_SetNum(4, 11); 
        if(current_floor < 2) Display_SetNum(5, 22); 
        else Display_SetNum(5, current_floor - 1);

        // LED_PORT = ~(1 << current_floor); // Removed

        if(ext_input_mode == 0) {
            LCD_ShowStr(0, 0, "IDLE      ");
            if(lcd_idle_flag == 0) {
                if(Config.logic_mode == MODE_PEAK_UP) LCD_ShowStr(0, 1, "MODE: PEAK-U");
                else if(Config.logic_mode == MODE_PEAK_DOWN) LCD_ShowStr(0, 1, "MODE: PEAK-D");
                else LCD_ShowStr(0, 1, "MODE: NORM  ");
                lcd_idle_flag = 1;
            }
        }
    }
}

u8 Count_Car_Requests() {
    u8 i, cnt = 0;
    for(i=0; i<=10; i++) if(Request_Car[i]) cnt++;
    return cnt;
}

void Clear_Car_Requests() {
    u8 i;
    for(i=0; i<=10; i++) Request_Car[i] = 0;
}

void Door_Process(u8 key) {
    u16 door_limit_val = Get_Door_Wait_Limit(); 

    if (key == 0x0A) { State = STATE_EMERGENCY; return; }

    current_total_weight = current_passengers * 7; 

    if (current_total_weight > Config.max_weight) {
        State = STATE_OVERLOAD;
    }

    if (State == STATE_OVERLOAD) {
        LCD_ShowStr(0, 0, "OVERLOAD! ");
        LCD_ShowStr(0, 1, "REDUCE PAX");
        // LED_PORT = 0xFF; // Removed
        
        Display_SetNum(0, 16); Display_SetNum(1, 13); Display_SetNum(2, 11); 
        Display_SetNum(3, 12); Display_SetNum(4, 20); Display_SetNum(5, 11); 
        
        if (key != 0xFF && key < 10) {
             current_passengers = key; 
             if (current_passengers * 7 <= Config.max_weight) {
                 State = STATE_DOOR; 
                 LCD_ShowStr(0, 0, "OPEN      ");
                 LCD_ShowStr(0, 1, "          ");
             }
        }
        return; 
    }

    if(door_timer < door_limit_val) { 
        // LED_PORT = 0xFF; // Removed

        if(door_timer == 0) {
            LCD_ShowStr(0, 0, "OPEN      ");
            LCD_ShowStr(0, 1, "PAX: ");
            LCD_ShowInt(5, 1, current_passengers);
            if (current_passengers <= 1 && Count_Car_Requests() > 3) {
                Clear_Car_Requests(); 
                LCD_ShowStr(8, 1, "!CLR!"); 
            }
        }

        if (key != 0xFF && key <= 9) {
            current_passengers = key; 
            LCD_ShowInt(5, 1, current_passengers);
            current_total_weight = current_passengers * 7;
            if (current_total_weight > Config.max_weight) {
                State = STATE_OVERLOAD; return;
            }
        }

        if((sys_tick / 50) % 2 == 0) {
            Display_SetNum(0, 16); Display_SetNum(1, 12); 
        } else {
            Display_SetNum(0, 11); Display_SetNum(1, 11); 
        }
        Show_Floor_2Digit(4, current_floor);
        Display_SetNum(2, 11); Display_SetNum(3, 11);

        if(key == 0x0D) door_timer = door_limit_val; 
    } 
    else { 
        if(door_timer == door_limit_val) LCD_ShowStr(0, 0, "CLOSE     ");
        
        if((sys_tick / 50) % 2 == 0) {
            Display_SetNum(0, 17); Display_SetNum(1, 13); 
        } else {
            Display_SetNum(0, 11); Display_SetNum(1, 11); 
        }
        Show_Floor_2Digit(4, current_floor);
        Display_SetNum(2, 11); Display_SetNum(3, 11);

        if(key == 0x0C) door_timer = 0; 
    }

    Request_Car[current_floor] = 0;
    if(current_dir == DIR_UP) Request_Up[current_floor] = 0;
    if(current_dir == DIR_DOWN) Request_Down[current_floor] = 0;

    door_timer++;
    if(door_timer >= (door_limit_val + 200)) { 
        State = STATE_IDLE; 
        door_timer = 0;
        last_lcd_dir = DIR_STOP; 
        lcd_idle_flag = 0;
    }
}

void Emergency_Process(u8 key) {
    // LED_PORT = 0x00; // Removed
    Display_SetNum(0, 19); Display_SetNum(1, 18); Display_SetNum(2, 18); 
    Clear_Disp(3);
    if (key == 0x0F) {
        State = STATE_IDLE;
        LCD_ShowStr(0, 0, "RESET...  ");
        { u16 i=5000; while(i--); }
    }
}

void PowerFail_Process() {
    // LED_PORT = 0xFF; // Removed
    LCD_ShowStr(0, 0, "LOW BATT  ");
    LCD_ShowStr(0, 1, "EVACUATE  ");
    if((sys_tick / 50) % 2 == 0) {
        Display_SetNum(0, 13); Display_SetNum(1, 16); Display_SetNum(2, 22); 
        Display_SetNum(3, 20); Display_SetNum(4, 26); Display_SetNum(5, 26); 
    } else {
        Clear_Disp(0);
    }
}