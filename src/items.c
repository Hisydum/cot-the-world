#include <pmdsky.h>
#include <cot.h>

#include "dungeon_custom_symbols.h"
#include "items.h"

struct entity * SpawnWeirdEntity(struct position * position, struct item * item) {
    struct entity * item_entity = SpawnItemEntity(position);
    if (item_entity != NULL) {
        struct item * item_data = item_entity->info;
        
        item_data->f_exists = item->f_exists;
        item_data->id = item->id;
        item_entity->is_visible = true;
        item_entity->type = 4;
    }
    return item_entity;
}

void MoveEntity(struct entity * item, int32_t x_offset, int32_t y_offset) {
    
    item->pixel_pos.x += x_offset;
    item->pixel_pos.y += y_offset;
    
}

void AnimateItem(struct entity * item, enum direction_id direction, int32_t x_destination, int32_t y_destination, int16_t steps) {
    x_destination -= 2560;
    y_destination -= 2560;
    
    int32_t x = (x_destination - item->pixel_pos.x) / steps;
    int32_t y = (y_destination - item->pixel_pos.y) / steps;

    for (int32_t i = 1; i <= steps; i++) {
        MoveEntity(item, x, y);
        ItemGraphicsRelatedFunction(item, 0, 0, direction, 1);
        AdvanceFrame(0x25);
    }

    item->pixel_pos.x = x_destination;
    item->pixel_pos.y = y_destination;
    ItemGraphicsRelatedFunction(item, 0, 0, direction, 1);
    AdvanceFrame(0x25);
    UpdateSpritesColorTable();
}
