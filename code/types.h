#ifndef _TYPES_H_
#define _TYPES_H_

typedef unsigned char u8;
typedef unsigned int u16;
typedef char s8;

// ???????
typedef enum {
    STATE_AUTH,     // 0: ??????
    STATE_SETUP,    // 1: ????
    STATE_IDLE,     // 2: ??
    STATE_RUN,      // 3: ???
    STATE_DOOR      // 4: ??/????
} SystemState_t;

// ??????
typedef enum {
    DIR_STOP = 0,
    DIR_UP   = 1,
    DIR_DOWN = 2
} Direction_t;

// ???? (-2 ? 8 ?,? 11 ?)
// ??????: 0=B2, 1=B1, 2=1F, ..., 10=8F
#define MIN_FLOOR_INDEX 0
#define MAX_FLOOR_INDEX 10
#define FLOOR_OFFSET    2   // ???? = ?? - 2

// ???????
typedef struct {
    u8 max_passengers;
    u8 max_weight;      // ????? 10kg
    u8 logic_mode;      // 0: FIFO, 1: Nearest/Scan
    u8 password[6];
} SystemConfig_t;

#endif