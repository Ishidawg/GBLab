#include "Banks/SetAutoBank.h"

#include "Scroll.h"
#include "SpriteManager.h"
#include "ZGBMain.h"

IMPORT_MAP(map);

// const UINT8 center_y = (144 >> 2) - 16;
UINT8 collision_tiles[] = {1, 0};

void START() {
  scroll_target = SpriteManagerAdd(SpritePlayer, 32, 100);
  // SpriteManagerAdd(SpriteEnemy, 64, center_y);
  InitScroll(BANK(map), &map, collision_tiles, 0);
}

void UPDATE() {}
