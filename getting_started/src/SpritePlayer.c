#include "Banks/SetAutoBank.h"
#include "Keys.h"
#include "Sound.h"
#include "SpriteManager.h"
#include "ZGBMain.h"

// How many sprites, Actual sprites
// {0, 1}
const UINT8 idle_player[] = {1, 0};
const UINT8 walk_player[] = {2, 1, 2};
const UINT8 gravity = 4;

// delta_time will be 0 if the frame rate is about 60fps, otherwise 1
void PlayerMovement(delta_time) {
  if (!KEY_PRESSED(J_UP)) {
    // Force gravity on Y axis
    TranslateSprite(THIS, 0, gravity << delta_time);
  } else {
    TranslateSprite(THIS, 0, -gravity << delta_time);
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
