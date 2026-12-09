#include "Banks/SetAutoBank.h"

#include "Music.h"
#include "Scroll.h"
#include "SpriteManager.h"
#include "ZGBMain.h"

DECLARE_MUSIC(music);
IMPORT_MAP(map);
IMPORT_MAP(hud);

UINT8 collision_tiles[] = {1, 0};

void START() {
  scroll_target = SpriteManagerAdd(SpritePlayer, 32, 100);
  InitScroll(BANK(map), &map, collision_tiles, 0);
  PlayMusic(music, 1);

  INIT_HUD(hud);
}

void UPDATE() {}
