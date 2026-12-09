#include "Banks/SetAutoBank.h"
#include "Keys.h"
#include "Sound.h"
#include "SpriteManager.h"
#include "ZGBMain.h"
#include <stdbool.h>

#define HEIGTH_UNITS 32
#define GRAVITY 1
#define JUMP_SPEED 4
#define MAX_FALL_SPEED 6

// typedef struct {
//   INT8 vx;
//   INT8 vy;
// } CUSTOM_DATA;

// How many sprites, Actual sprites
// {0, 1}
const UINT8 idle_player[] = {1, 0};
const UINT8 walk_player[] = {2, 1, 2};
bool is_jumping = false;
UINT8 jump_speed = JUMP_SPEED;

// TODO: CREATE A CUSTOM_DATA STRUCTURE
UINT8 vy = 0;
bool on_ground = false;

// f(x) = ax^2 + bx + c
// f(x) = vertical position (y)
// x    = time since jump start
// a    = gravity (needs to be negative to be downwards)
// b    = velocity (needs to be positive to be upwards)

// y = -0.5g * t^2 + b * t

// delta_time will be 0 if the frame rate is about 60fps, otherwise 1
void PlayerMovement() {
  if (vy < MAX_FALL_SPEED) {
    vy += GRAVITY;
  }

  if (TranslateSprite(THIS, 0, vy << delta_time)) {
    on_ground = vy > 0;
    vy = 0;
  } else {
    on_ground = false;
  }

  if (KEY_TICKED(J_UP) && on_ground) {
    vy = -jump_speed;
  }
  if (KEY_PRESSED(J_LEFT)) {
    TranslateSprite(THIS, -1 << delta_time, 0);
    SetSpriteAnim(THIS, walk_player, 10);
  }
  if (KEY_PRESSED(J_RIGHT)) {
    TranslateSprite(THIS, 1 << delta_time, 0);
    SetSpriteAnim(THIS, walk_player, 10);
  }
  if (keys == 0) {
    SetSpriteAnim(THIS, idle_player, 10);
  }
}

void START() {}

void UPDATE() {
  UINT8 i;
  Sprite *spr;

  PlayerMovement();

  SPRITEMANAGER_ITERATE(i, spr) {
    if (spr->type == SpriteEnemyHorizontal ||
        spr->type == SpriteEnemyVertical) {
      if (CheckCollision(THIS, spr)) {
        PlayFx(CHANNEL_1, 18, 0x4f, 0xc7, 0xf3, 0x73, 0x86);
        SetState(StateGame);
      }
    }
  }
}

void DESTROY() {}
