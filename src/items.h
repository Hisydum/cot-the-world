#pragma once

#include <pmdsky.h>
#include <cot.h>

struct entity * SpawnWeirdEntity(struct position * position, struct item * item);
void MoveEntity(struct entity * item, int32_t x_offset, int32_t y_offset);
void AnimateItem(struct entity * item, enum direction_id direction, int32_t x_destination, int32_t y_destination, int16_t steps);
