#include "Banks/SetAutoBank.h"
#include "Keys.h"
#include "Scroll.h"
#include "Sound.h"
#include "SpriteManager.h"
#include "ZGBMain.h"
#include <stdbool.h>

#define GRAVITY(height, time) ((2 * height) / (time ^ 2))
#define INITIAL_V(height, time) ((2 * height) / time)

typedef struct {
  INT8 vx;
  INT8 vy;
  INT8 life;
  bool on_ground;
} CUSTOM_DATA;

// How many sprites, Actual sprites
// {0, 1}
const UINT8 idle_player[] = {1, 0};
const UINT8 walk_player[] = {2, 1, 2};

INT8 gravity = GRAVITY(20, 2);
INT8 initial_v = INITIAL_V(20, 2); // NEED TO BE NEGATIVE

// delta_time will be 0 if the frame rate is about 60fps, otherwise 1
void PlayerMovement() {
  CUSTOM_DATA *data = (CUSTOM_DATA *)THIS->custom_data;

  data->vy += gravity << delta_time;
  THIS->y += data->vy << delta_time;

  // if (data->vy < MAX_FALL_SPEED) {
  //   data->vy += GRAVITY;
  // }
  // if (TranslateSprite(THIS, 0, data->vy << delta_time)) {
  //   on_ground = data->vy > 0;
  //   data->vy = 0;
  // } else {
  //   on_ground = false;
  // }

  if (TranslateSprite(THIS, 0, data->vy << delta_time)) {
    data->on_ground = true;
  }

  if (KEY_PRESSED(J_LEFT)) {
    data->vx = -1;
  }
  if (KEY_PRESSED(J_RIGHT)) {
    data->vx = 1;
  }
  if (KEY_TICKED(J_A) && data->on_ground) {
    data->vy = -initial_v;
    data->on_ground = false;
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
  data->life = 3;
}

// TODO: understand 1 : 2
void UpdateHudLife() {
  CUSTOM_DATA *data = (CUSTOM_DATA *)THIS->custom_data;
  for (UINT8 i = 0; i < 3; i++) {
    UPDATE_HUD_TILE(16 + i, 0, i < data->life ? 1 : 2);
  }
}

void UPDATE() {
  CUSTOM_DATA *data = (CUSTOM_DATA *)THIS->custom_data;
  UINT8 i;
  Sprite *spr;

  PlayerMovement();

  SPRITEMANAGER_ITERATE(i, spr) {
    if (spr->type == SpriteEnemyHorizontal ||
        spr->type == SpriteEnemyVertical) {
      if (CheckCollision(THIS, spr)) {
        PlayFx(CHANNEL_1, 18, 0x4f, 0xc7, 0xf3, 0x73, 0x86);

        SpriteManagerRemove(i);
        data->life -= 1;
        UpdateHudLife();
        if (!data->life) {
          SetState(StateGame);
        }
      }
    }
  }
}

void DESTROY() {}
