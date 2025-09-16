#define MOVE_EXCAVATE 361
#include <pmdsky.h>
#include <cot.h>
#include "dungeon_custom_symbols.h"
#include "extern.h"
#include "common_functions.h"

/*
// Implements the "Body Press" move
// Based on https://github.com/Adex-8x/EoS-ASM-Effects/blob/main/moves/gen8/body_press.asm
// Deals damage based on the user's defense instead of attack stat
static bool MoveBodyPress(struct entity *user, struct entity *target, struct move *move)
{
  if (user->type == ENTITY_MONSTER)
  {
    struct monster *user_monster = (struct monster *)user->info;

    int old_attack = user_monster->offensive_stats[0];
    user_monster->offensive_stats[0] = user_monster->defensive_stats[0];

    bool dealt_damage = DealDamage(user, target, move, 0x100, ITEM_NOTHING);

    user_monster->offensive_stats[0] = old_attack;

    return dealt_damage;
  }
  return false;
}*/

static void MoveTheWorld(struct entity *user, struct entity *target, struct move *move)
{
  if (user->type == ENTITY_MONSTER)
  {
    struct monster *user_monster = (struct monster *)user->info;

    LogMessage(user, "The World! Time has stopped!", true);
    
    user_monster->statuses.unk_sped_up_tracker = 1;
    user_monster->already_acted = false;
    user_monster->statuses.speed_stage = 5;
    time_stop_turns = 10;
    time_stop_owner = user;
    
    for (uint8_t i = 0; i < 5; i++)
    {
      user_monster->statuses.speed_up_counters[i] = 10;
    }
    
    for (uint16_t i = 0; i < 6; i++)
    {
      struct position pp;
        pp.x = user->pos.x + RandRangeSafe(-5, 5);
        pp.y = user->pos.y + RandRangeSafe(-5, 5);
        PlayEffectAnimationPos(&pp, 85, false);
        for (uint16_t j = 0; j < 5; j++)
        {
          AdvanceFrame(0x25);
        }
    }

    for (uint16_t i = 0; i < 256; i++) // screen color invert animation
    {
      DUNGEON_PTR->color_table[i].r = 255 - DUNGEON_PTR->color_table[i].r;
      DUNGEON_PTR->color_table[i].g = 255 - DUNGEON_PTR->color_table[i].g;
      DUNGEON_PTR->color_table[i].b = 255 - DUNGEON_PTR->color_table[i].b;

      if (i % 4 == 0)
      {
        AdvanceFrame(0x25);
        UpdateSpritesColorTable();
      }
    }

    for (uint16_t i = 0; i < 12; i++)
    {
      AdvanceFrame(0x25);
    }

    struct rgba * normal_color_table = GetWeatherColorTable(WEATHER_CLEAR);
    for (uint16_t i = 0; i < 256; i++)
    {
      DUNGEON_PTR->color_table[i].r = normal_color_table->r;
      DUNGEON_PTR->color_table[i].g = normal_color_table->g;
      DUNGEON_PTR->color_table[i].b = normal_color_table->b;
      normal_color_table++;
    }
    UpdateSpritesColorTable();
  }
  // gotta also make other monsters have their animation frozen
}

// Called when using moves. Should return true if a custom effect was applied.
// This function is only called if the move doesn't fail due to a missing target
bool CustomApplyMoveEffect(
    move_effect_input *data, struct entity *user, struct entity *target, struct move *move)
{
  switch (data->move_id)
  {
  /*case MOVE_SCRATCH:
    // Replace move 260 (Scratch) with custom Body Press effect
    data->out_dealt_damage = MoveBodyPress(user, target, move);
    // Return true to signal that we've handled the effect
    return true;*/
  case MOVE_EXCAVATE:
    MoveTheWorld(user, target, move);
    return true;
  default:
    return false;
  }
}
