#include "Banks/SetAutoBank.h"
#include "Keys.h"
#include "SpriteManager.h"
#include "ZGBMain.h"

// How many sprites, Actual sprites
// {0, 1}
const UINT8 idle_player[] = {1, 0};
const UINT8 walk_player[] = {2, 1, 2};

void START() {}

void UPDATE() {
  UINT8 i;
  Sprite *spr;

  // THIS -> y == this.y
  if (KEY_PRESSED(J_UP)) {
    // THIS -> y --;
    TranslateSprite(THIS, 0, -1);
    SetSpriteAnim(THIS, walk_player, 10);
  }
  if (KEY_PRESSED(J_DOWN)) {
    // THIS -> y ++;
    TranslateSprite(THIS, 0, 1);
    SetSpriteAnim(THIS, walk_player, 10);
  }
  if (KEY_PRESSED(J_LEFT)) {
    // THIS -> x --;
    TranslateSprite(THIS, -1, 0);
    SetSpriteAnim(THIS, walk_player, 10);
  }
  if (KEY_PRESSED(J_RIGHT)) {
    // THIS -> x ++;
    TranslateSprite(THIS, 1, 0);
    SetSpriteAnim(THIS, walk_player, 10);
  }
  if (keys == 0) {
    SetSpriteAnim(THIS, idle_player, 10);
  }

  SPRITEMANAGER_ITERATE(i, spr) {
    if (spr->type == SpriteEnemy) {
      if (CheckCollision(THIS, spr)) {
        SetState(StateGame);
      }
    }
  }
}

void DESTROY() {}
