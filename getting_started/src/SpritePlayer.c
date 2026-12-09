#include "Banks/SetAutoBank.h"
#include "Keys.h"
#include "Sound.h"
#include "SpriteManager.h"
#include "ZGBMain.h"
#include <stdbool.h>

#define H 32
#define T 2
#define SPEED 10 // unused
#define GRAVITY (H / (2 * T << 4))
#define JUMP_SPEED ((2 * H * GRAVITY) * (2 * H * GRAVITY))

// typedef struct {
//   INT8 vx;
//   INT8 vy;
// } CUSTOM_DATA;

// How many sprites, Actual sprites
// {0, 1}
const UINT8 idle_player[] = {1, 0};
const UINT8 walk_player[] = {2, 1, 2};
bool is_jumping = false;
UINT8 gravity = GRAVITY;
UINT8 jump_speed = JUMP_SPEED;

// UINT8 gravity = H / (2 * (T << 4));
// UINT8 jump_speed = (2 * H * gravity) * (2 * H * gravity);

// f(x) = ax^2 + bx + c
// f(x) = vertical position (y)
// x    = time since jump start
// a    = gravity (needs to be negative to be downwards)
// b    = velocity (needs to be positive to be upwards)

// y = -0.5g * t^2 + b * t

// delta_time will be 0 if the frame rate is about 60fps, otherwise 1
void PlayerMovement(delta_time) {
  if (TranslateSprite(THIS, 0, 1 << delta_time) && !is_jumping &&
      KEY_PRESSED(J_UP)) {
    TranslateSprite(THIS, 0, jump_speed << delta_time);
    is_jumping = true;
  } else if (TranslateSprite(THIS, 0, 1 << delta_time) && is_jumping) {
    is_jumping = false;
  }

  if (KEY_PRESSED(J_DOWN)) {
    TranslateSprite(THIS, 0, 1 << delta_time);
    SetSpriteAnim(THIS, walk_player, 10);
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

void START() {
  // CUSTOM_DATA *data = (CUSTOM_DATA *)THIS->custom_data;
}

void UPDATE() {
  UINT8 i;
  Sprite *spr;

  PlayerMovement(delta_time);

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
