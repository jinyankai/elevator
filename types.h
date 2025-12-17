#ifndef _TYPES_H_
#define _TYPES_H_

typedef unsigned char u8;
typedef unsigned int u16;
typedef char s8;

// 系统状态定义
typedef enum {
    STATE_AUTH,         // 0: 认证
    STATE_SETUP,        // 1: 设置
    STATE_IDLE,         // 2: 空闲
    STATE_RUN,          // 3: 运行
    STATE_DOOR,         // 4: 开门/关门
    STATE_OVERLOAD,     // 5: 超载报警
    STATE_EMERGENCY,    // 6: 紧急停止
    STATE_POWER_FAIL,   // 7: 掉电保护
    STATE_PWD_CHANGE    // 8: 修改密码 (新)
} SystemState_t;

// 运行方向
typedef enum {
    DIR_STOP = 0,
    DIR_UP   = 1,
    DIR_DOWN = 2
} Direction_t;

// 楼层定义
#define MIN_FLOOR_INDEX 0
#define MAX_FLOOR_INDEX 10

// 调度模式
typedef enum {
    MODE_NORMAL = 0,    // 普通 SCAN 模式
    MODE_PEAK_UP = 1,   // 上班高峰 (自动加速 + 回底层)
    MODE_PEAK_DOWN = 2  // 下班高峰 (自动加速 + 回顶层)
} LogicMode_t;

// 系统配置结构体
typedef struct {
    u8 max_passengers;  // 最大人数
    u16 max_weight;     // 最大载重 (单位 10kg)
    u8 logic_mode;      // 调度模式
    u8 speed_level;     // 运行速度 (0:Normal, 1:Fast)
    u8 door_speed;      // 门开关速度 (0:Normal, 1:Fast)
    u8 max_floor;       // 最大服务楼层 (0-10)
    u8 password[6];     // 密码
} SystemConfig_t;

#endif