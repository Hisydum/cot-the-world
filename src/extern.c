#include <pmdsky.h>
#include <cot.h>

#include "extern.h"

uint8_t time_stop_turns = 0;
struct entity *time_stop_owner = NULL;
struct entity * knives[5];
struct entity * knives_target = NULL;
enum direction_id knives_direction = DIR_NONE;