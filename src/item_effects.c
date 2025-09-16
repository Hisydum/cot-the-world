#define ITEM_KNIVES 11
#include <pmdsky.h>
#include <cot.h>
#include "items.h"
#include "common_functions.h"
#include "dungeon_custom_symbols.h"
#include "extern.h"

// Elixir: Refills 10 PP of each move
/*
static void ItemElixir(struct entity* target) {
  if (target->type == ENTITY_MONSTER) {
    struct monster* target_monster = (struct monster*) target->info;
    for (int i = 0; i < 4; i++) {
      struct move* current_move = &target_monster->moves[i];
      uint8_t max_pp = GetMaxPp(current_move);
      int new_pp = current_move->pp + 10;
      if (new_pp > max_pp) {
        new_pp = max_pp;
      }
      current_move->pp = new_pp;
    }
  }
}*/

static void ItemKnives(struct entity* user, struct entity* target, bool is_thrown, struct item* item) {
  if (target->type == ENTITY_MONSTER) {
    
    struct monster* user_monster = (struct monster*) user->info;

    if (is_thrown) {
      struct move proj_move;
      InitMove(&proj_move, MOVE_PROJECTILE);

      DealDamageProjectile(user, target, &proj_move, 32, 0x100, ITEM_KNIVES);
    }
    else if (time_stop_turns > 0 && time_stop_owner == user) {
      struct entity * monster_in_front = FindMonsterInFront(user, 10);

      if (monster_in_front != NULL) {
        if (knives_target != NULL) {
          AddItemToBagNoHeld(item);
          LogMessage(user, "The move failed!", true);
          return;
        }

        struct entity * projs[5];

        struct position positions[5];
        struct direction_id_8 dir = user_monster->action.direction;
        int16_t x = DIRECTIONS_XY[dir.val][0];
        int16_t y = DIRECTIONS_XY[dir.val][1];

        positions[0].x = x * 2 + user->pos.x;
        positions[0].y = y * 2 + user->pos.y;
        if (dir.val % 2 == 0) {
          positions[1].x = positions[0].x + y * 2;
          positions[1].y = positions[0].y + x * 2;
          positions[2].x = positions[0].x - y * 2;
          positions[2].y = positions[0].y - x * 2;

          positions[3].x = positions[0].x + y;
          positions[3].y = positions[0].y + x;
          positions[4].x = positions[0].x - y;
          positions[4].y = positions[0].y - x;
        }
        else {
          positions[1].x = positions[0].x;
          positions[1].y = positions[0].y + x;
          positions[2].x = positions[0].x + y;
          positions[2].y = positions[0].y;

          positions[3].x = positions[0].x + y;
          positions[3].y = positions[0].y + x * -1;
          positions[4].x = positions[0].x + y * -1;
          positions[4].y = positions[0].y + x;
        }

        for (uint8_t i = 0; i < 5; i++) {
          projs[i] = SpawnWeirdEntity(&user->pos, item);

          if (projs[i] == NULL) {
            if (i == 0) {
              AddItemToBagNoHeld(item);
              LogMessage(user, "The move failed!", true);
              return;
            }
            else {
              break;
            }
          }
          else {
            if (i == 0) {
              knives_target = monster_in_front;
              knives_direction = dir.val;
            }
          }

          PlaySeByIdVolume(259, 2048);

          projs[i]->pos.x = positions[i].x;
          projs[i]->pos.y = positions[i].y;

          struct entity * animate = projs[i];
          
          AnimateItem(animate, dir.val, PosToPixelPos(positions[i].x), PosToPixelPos(positions[i].y), 10 + 0xFFFF); // this overflow is to trick the compiler into working i swear it wouldn't let me divide anything other than 15
          DUNGEON_PTR->n_items++;

          AdvanceFrame(0x25);
          AdvanceFrame(0x25);

          knives[i] = projs[i];

        }
        
      }
      else {
        LogMessage(user, "No target was found!", true);
        AddItemToBagNoHeld(item);
      }
    }
    else {
      struct entity * monster_in_front = FindMonsterInFront(user, 10);
      if (monster_in_front != NULL) {
        for (uint8_t i = 0; i < 3; i++) {
          struct entity * weird = SpawnWeirdEntity(&user->pos, item);
          if (weird == NULL) {
            LogMessage(user, "The move failed!", true);
            if (i == 0) AddItemToBagNoHeld(item);
            return;
          }
          
          struct direction_id_8 dir = user_monster->action.direction;
          AnimateItem(weird, dir.val, monster_in_front->pixel_pos.x, monster_in_front->pixel_pos.y, 15);
          weird->pos.x = monster_in_front->pos.x;
          weird->pos.y = monster_in_front->pos.y;
          //DUNGEON_PTR->n_items++; // this is important when placing the item
          
          struct move proj_move;
          InitMove(&proj_move, MOVE_PROJECTILE);
          weird->type = ENTITY_NOTHING;
          DealDamageProjectile(user, monster_in_front, &proj_move, 12, 0x100, ITEM_KNIVES);

          if (((struct monster *)monster_in_front->info)->hp <= 0) break;          
        }
      }
      else {
        LogMessage(user, "No target was found!", true);
        AddItemToBagNoHeld(item);
      }
    }

  }
}

// Called when using items. Should return true if a custom effect was applied.
bool CustomApplyItemEffect(
  struct entity* user, struct entity* target, struct item* item, bool is_thrown
) {
  switch (item->id.val) {
    /*case ITEM_MAX_ELIXIR:
      // Replace item 99 (Max Elixir) with custom Elixir effect
      ItemElixir(target);
      // Return true to signal that we've handled the effect
      return true;*/
    case ITEM_KNIVES:
      ItemKnives(user, target, is_thrown, item);
      return true;
    default:
      return false;
  }
}
