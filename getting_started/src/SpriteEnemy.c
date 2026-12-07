#include "Banks/SetAutoBank.h"
#include "SpriteManager.h"

// How many sprites, Actual sprites
// {0, 1}
const UINT8 walk_enemy[] = {3, 0, 1, 2};
// INT8 dir_x = 1;

typedef struct {
    INT8 vy;
} CUSTOM_DATA;

void START() {
    // "Transform the value of This.custom_data to *CUSTOM_DATA"
    // ptr data = This.custom_data (CUSTOM_DATA*)
    CUSTOM_DATA* data = (CUSTOM_DATA*)THIS -> custom_data;
    data -> vy = 1;
}

void UPDATE() {
    CUSTOM_DATA* data = (CUSTOM_DATA*)THIS -> custom_data;

    if (TranslateSprite(THIS, 0, data -> vy)) {
        data -> vy = -data -> vy;
    }

    // Old way of doing things
    // 298 = End of the map
    // 8   = Start of the map
    // if(THIS -> x >= 296 ) {
    //     dir_x = -1;
    // } else if (THIS -> x <=  8) {
    //     dir_x = 1;
    // }
    // TranslateSprite(THIS, dir_x, 0);

    SetSpriteAnim(THIS, walk_enemy, 10);

}

void DESTROY() {
}
