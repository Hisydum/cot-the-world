#include <pmdsky.h>
#include <cot.h>

struct entity * FindMonsterInFront(struct entity * monster, int16_t length) {
    struct monster * monster_info = (struct monster *) monster->info;
    struct direction_id_8 direction = monster_info->action.direction; 
    int16_t x = DIRECTIONS_XY[direction.val][0];
    int16_t y = DIRECTIONS_XY[direction.val][1];
    struct tile * tile;
    struct entity * monster_in_tile;
    
    for (int16_t i = 1; i <= length; i++) {
        tile = GetTileSafe(monster->pos.x + i * x, monster->pos.y + i * y);
        monster_in_tile = tile->monster;
        if (monster_in_tile != NULL) {
            return monster_in_tile;
        }
    }
    return NULL;
}

int32_t PosToPixelPos(int16_t pos) {
    return (pos * 0x18 + 0xc) * 0x100;
}