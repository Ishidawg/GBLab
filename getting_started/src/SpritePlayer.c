#include "Banks/SetAutoBank.h"
#include "Keys.h"
#include "Sound.h"
#include "SpriteManager.h"
#include "ZGBMain.h"
#include <stdbool.h>

#define GRAVITY 1
#define JUMP_SPEED 6
#define MAX_FALL_SPEED 20

typedef struct {
  INT8 vx;
  INT8 vy;
} CUSTOM_DATA;

// How many sprites, Actual sprites
// {0, 1}
const UINT8 idle_player[] = {1, 0};
const UINT8 walk_player[] = {2, 1, 2};
bool is_jumping = false;
UINT8 jump_speed = JUMP_SPEED;
bool on_ground = false;

// delta_time will be 0 if the frame rate is about 60fps, otherwise 1
void PlayerMovement() {
  CUSTOM_DATA *data = (CUSTOM_DATA *)THIS->custom_data;

  if (data->vy < MAX_FALL_SPEED) {
    data->vy += GRAVITY;
  }

  if (TranslateSprite(THIS, 0, data->vy << delta_time)) {
    on_ground = data->vy > 0;
    data->vy = 0;
  } else {
    on_ground = false;
  }

  if (KEY_TICKED(J_A) && on_ground) {
    data->vy = -jump_speed;
  }
  if (KEY_PRESSED(J_LEFT)) {
    data->vx = -1;
  }
  if (KEY_PRESSED(J_RIGHT)) {
    data->vx = 1;
  }

  if (keys == 0 || KEY_PRESSED(J_DOWN)) {
    data->vx = 0;
    SetSpriteAnim(THIS, idle_player, 10);
  } else {
    SetSpriteAnim(THIS, walk_player, 10);
  }

  TranslateSprite(THIS, data->vx << delta_time, data->vy << delta_time);
}

void START() {
  CUSTOM_DATA *data = (CUSTOM_DATA *)THIS->custom_data;
  *data = (CUSTOM_DATA){0};
}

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
