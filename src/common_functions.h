#pragma once

#include <pmdsky.h>
#include <cot.h>

struct entity * FindMonsterInFront(struct entity * monster, int16_t length);
int32_t PosToPixelPos(int16_t pos);