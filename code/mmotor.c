#include "config.h"
#include "types.h"

// ????
extern u8 DisplayBuffer[8];
extern void LCD_ShowStr(u8 x, u8 y, char *str);

// ??????
s8 current_floor = 0; // ?? 0-10
s8 target_floor = -1;
Direction_t current_dir = DIR_STOP;

// ????
u8 Request_Up[11] = {0};
u8 Request_Down[11] = {0};
u8 Request_Car[11] = {0};

// ????
void Motor_AddRequest(s8 floor, Direction_t dir) {
    if(floor < 0 || floor > 10) return;
    if(dir == DIR_STOP) Request_Car[floor] = 1; 
    else if(dir == DIR_UP) Request_Up[floor] = 1;
    else if(dir == DIR_DOWN) Request_Down[floor] = 1;
}

// ??????
void Motor_Logic_Scan() {
    s8 i;
    u8 has_req_above = 0;
    u8 has_req_below = 0;
    u8 stop_here = 0;

    // 1. ??????????
    if(current_dir == DIR_UP) {
        if(Request_Car[current_floor] || Request_Up[current_floor]) stop_here = 1;
        if(Request_Down[current_floor] && !has_req_above) {
             // ????
        }
    } else if(current_dir == DIR_DOWN) {
        if(Request_Car[current_floor] || Request_Down[current_floor]) stop_here = 1;
    } else {
        if(Request_Car[current_floor] || Request_Up[current_floor] || Request_Down[current_floor]) stop_here = 1;
    }

    if(stop_here) {
        Request_Car[current_floor] = 0;
        if(current_dir == DIR_UP) Request_Up[current_floor] = 0;
        if(current_dir == DIR_DOWN) Request_Down[current_floor] = 0;
        return; 
    }

    // 2. ????
    for(i = current_floor + 1; i <= 10; i++) {
        if(Request_Car[i] || Request_Up[i] || Request_Down[i]) has_req_above = 1;
    }
    for(i = current_floor - 1; i >= 0; i--) {
        if(Request_Car[i] || Request_Up[i] || Request_Down[i]) has_req_below = 1;
    }

    if(current_dir == DIR_STOP) {
        if(has_req_above) current_dir = DIR_UP;
        else if(has_req_below) current_dir = DIR_DOWN;
    } else if(current_dir == DIR_UP) {
        if(!has_req_above && has_req_below) current_dir = DIR_DOWN;
        else if(!has_req_above && !has_req_below) current_dir = DIR_STOP;
    } else if(current_dir == DIR_DOWN) {
        if(!has_req_below && has_req_above) current_dir = DIR_UP;
        else if(!has_req_below && !has_req_above) current_dir = DIR_STOP;
    }
}