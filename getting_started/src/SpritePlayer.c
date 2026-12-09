#include "Banks/SetAutoBank.h"
#include "Keys.h"
#include "Sound.h"
#include "SpriteManager.h"
#include "ZGBMain.h"
#include <stdbool.h>

#define GRAVITY 1
#define JUMP_SPEED 6
#define MAX_FALL 4

const UINT8 idle_player[] = {1, 0};
const UINT8 walk_player[] = {2, 1, 2};
INT8 vy = 0;
bool on_ground = false;

void PlayerMovement(UINT8 delta_time) {
  if (vy < MAX_FALL) {
    vy += GRAVITY;
  }

  if (TranslateSprite(THIS, 0, vy << delta_time)) {
    on_ground = vy > 0;
    vy = 0;
  } else {
    on_ground = false;
  }

  if (on_ground && KEY_TICKED(J_UP)) {
    vy = -JUMP_SPEED;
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

void START() {}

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
