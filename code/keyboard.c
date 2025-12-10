#include "config.h"
#include "types.h"

// ?????
// 0 1 2 3
// 4 5 6 7
// 8 9 A B
// C D E F
u8 code KeyMap[16] = {
    0, 1, 2, 3,
    4, 5, 6, 7,
    8, 9, 0x0A, 0x0B, 
    0x0C, 0x0D, 0x0E, 0x0F 
};

// ??????????,???????
void Key_Delay() {
    u16 i = 5000; // ??? 5000
    while(i--);
}

// ????????
u8 Key_Scan() {
    u8 key_val = 0xFF;
    u8 row = 0, col = 0;
    u8 temp = 0;

    // --- ???:???????? ---
    KEY_PORT = 0xF0; 
    
    if(KEY_PORT != 0xF0) {
        Key_Delay(); // ????
        
        if(KEY_PORT != 0xF0) {
            // --- ??? ---
            temp = KEY_PORT;
            switch(temp & 0xF0) { 
                case 0xE0: col = 0; break;
                case 0xD0: col = 1; break;
                case 0xB0: col = 2; break;
                case 0x70: col = 3; break;
                default: return 0xFF;
            }

            // --- ??? ---
            KEY_PORT = 0x0F; 
            temp = KEY_PORT;
            switch(temp & 0x0F) {
                case 0x0E: row = 0; break;
                case 0x0D: row = 1; break;
                case 0x0B: row = 2; break;
                case 0x07: row = 3; break;
                default: return 0xFF;
            }

            // --- ???? ---
            key_val = row * 4 + col;
            if(key_val < 16) return KeyMap[key_val];
        }
    }

    return 0xFF; 
}