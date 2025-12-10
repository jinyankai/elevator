#include "config.h"
#include "global.h"

// ????
static u8 move_timer = 0;
static u16 door_timer = 0; // ????? (10ms/tick)
static u8 run_locked = 0;

// ?????? LCD ????,?????????????
static Direction_t last_lcd_dir = DIR_STOP; 
static u8 lcd_idle_flag = 0;

// ??:???? (? start ???????)
void Clear_Disp(u8 start) {
    u8 k;
    for(k=start; k<8; k++) Display_SetNum(k, 11); // 11=Blank
}

// ??:??????
u8 Check_Arrival() {
    if(Request_Car[current_floor]) return 1;
    if(current_dir == DIR_UP && Request_Up[current_floor]) return 1;
    if(current_dir == DIR_DOWN && Request_Down[current_floor]) return 1;
    
    // ????:???? (???????,???????)
    if(Request_Down[current_floor] && current_dir == DIR_UP) {
        return 1; 
    }
    if(Request_Up[current_floor] && current_dir == DIR_DOWN) {
        return 1;
    }
    return 0;
}

// ??:??????????????
s8 Get_Target_Floor() {
    s8 i;
    if(current_dir == DIR_UP) {
        // ????????
        for(i = current_floor + 1; i <= 10; i++) {
            if(Request_Car[i] || Request_Up[i] || Request_Down[i]) return i;
        }
    } else if(current_dir == DIR_DOWN) {
        // ????????
        for(i = current_floor - 1; i >= 0; i--) {
            if(Request_Car[i] || Request_Up[i] || Request_Down[i]) return i;
        }
    }
    return current_floor; // ?????(?????),?????
}

// ??:??????????
// ??????? (1 ? 2)
u8 Show_Floor_At(u8 pos, s8 floor_idx) {
    s8 safe_floor = floor_idx;
    if(safe_floor < 0) safe_floor = 0;
    if(safe_floor > 10) safe_floor = 10;

    if(safe_floor < 2) { // ??? (B1, B2)
        Display_SetNum(pos, 22); // b
        Display_SetNum(pos+1, 2 - safe_floor); 
        return 2;
    } else { // ??? (1-8)
        Display_SetNum(pos, safe_floor - 1); 
        return 1;
    }
}

// ---------------------------------------------------------
// ??????
// ---------------------------------------------------------

// ??????
void Run_Process(u8 key) {
    // ???????????????,?? C51/C89 ??
    s8 target_floor;
    u8 floor_len;
    s8 req_idx = -1; 

    Motor_Logic_Scan(); 
    
    // --- 1. ?????? ---
    if(key != 0xFF) {
        if(!run_locked) {
            run_locked = 1;
            req_idx = -1; // ??
            
            // ????: 1-8->1F-8F, 0->B1, 9->B2
            if(key >= 1 && key <= 8) req_idx = key + 1;
            else if(key == 0) req_idx = 1;
            else if(key == 9) req_idx = 0;
            
            if(req_idx != -1) {
                Motor_AddRequest(req_idx, DIR_STOP); // ????
            }
        }
    } else run_locked = 0;

    // --- 2. ???? ---
    if(current_dir != DIR_STOP) {
        State = STATE_RUN;
        lcd_idle_flag = 0; // ??????
        
        // LED: ?????
        LED_PORT = 0x00; 

        // === ????????? ===
        // Pos 0: ??
        if(current_dir == DIR_UP) Display_SetNum(0, 14); // U
        else Display_SetNum(0, 15); // d
        
        // Pos 1, 2: ??
        Display_SetNum(1, 10); 
        Display_SetNum(2, 10); 
        
        // Pos 3...: ????
        target_floor = Get_Target_Floor();
        floor_len = Show_Floor_At(3, target_floor);
        
        // ????:?????????????
        Clear_Disp(3 + floor_len);

        // === LCD ?? ===
        // ????????????? LCD
        if(current_dir != last_lcd_dir) {
            LCD_ShowStr(0, 0, (current_dir == DIR_UP) ? "UP... " : "DOWN..");
            last_lcd_dir = current_dir;
        }

        // ????
        if(++move_timer >= 100) { // 1????
            move_timer = 0;
            if(current_dir == DIR_UP) current_floor++;
            else current_floor--;
            
            // ????
            if(Check_Arrival()) {
                State = STATE_DOOR;
                door_timer = 0;
                last_lcd_dir = DIR_STOP; // ?? LCD ????
            }
        }
    } else {
        // ???? (IDLE)
        State = STATE_IDLE;
        last_lcd_dir = DIR_STOP; // ??????
        
        // ?????? (???)
        floor_len = Show_Floor_At(0, current_floor);
        Clear_Disp(floor_len); // ????
        
        // LED: ???????
        LED_PORT = ~(1 << current_floor); 
        
        // ?? LCD ?? (?????)
        if(lcd_idle_flag == 0) {
            LCD_ShowStr(0, 0, "IDLE  ");
            lcd_idle_flag = 1;
        }
    }
}

// ??????
void Door_Process(u8 key) {
    u8 floor_len;

    // --- ?? 1: ?? ---
    if(door_timer < 500) {
        LED_PORT = 0xFF; 

        // ???????????? LCD
        if(door_timer == 0) LCD_ShowStr(0, 0, "OPEN  ");

        // ???????
        if((sys_tick / 50) % 2 == 0) {
            Display_SetNum(0, 16); // O
            Display_SetNum(1, 12); // P
        } else {
            Display_SetNum(0, 11); // Blank
            Display_SetNum(1, 11); 
        }
        
        floor_len = Show_Floor_At(2, current_floor);
        Clear_Disp(2 + floor_len);

        if(key == 0x0D) door_timer = 500; // ????
    } 
    // --- ?? 2: ?? ---
    else {
        LED_PORT = 0xFF;

        // ???????????? LCD
        if(door_timer == 500) LCD_ShowStr(0, 0, "CLOSE ");

        if((sys_tick / 50) % 2 == 0) {
            Display_SetNum(0, 17); // C
            Display_SetNum(1, 13); // L
        } else {
            Display_SetNum(0, 11); 
            Display_SetNum(1, 11); 
        }
        Clear_Disp(2); 

        if(key == 0x0C) door_timer = 0; // ????
    }

    Request_Car[current_floor] = 0;
    if(current_dir == DIR_UP) Request_Up[current_floor] = 0;
    if(current_dir == DIR_DOWN) Request_Down[current_floor] = 0;

    door_timer++;
    if(door_timer >= 700) {
        State = STATE_IDLE; 
        door_timer = 0;
        last_lcd_dir = DIR_STOP; // ???? IDLE ???
        lcd_idle_flag = 0;
    }
}