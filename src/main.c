#include <pmdsky.h>
#include <cot.h>
#include "extern.h" 
#include "dungeon_custom_symbols.h"
#include "items.h" 

// Remove the comment in patches/patch.asm to enable this example patch.
// `attribute((used))` is required to prevent the compiler from optimizing out the function
// if it's only used in a patch.
/*__attribute__((used)) int CustomGetMovePower(struct entity* entity, struct move* move) {
  // Randomize move power
  int rolledPower = RandRange(1, 100);

  // Print the rolled value to the message log
  char messageBuffer[32];
  snprintf(messageBuffer, 32, "Rolled move power %d!", rolledPower);
  
  LogMessage(entity, messageBuffer, true);

  return rolledPower;
}*/

// You can add other patches here...

__attribute__((used)) bool HandleTimeStop() {

  if (time_stop_owner != NULL) {

    struct monster * user_monster = (struct monster *)time_stop_owner->info;

    if (DUNGEON_PTR->current_active_entity != time_stop_owner) return IsFloorOver();

    if (time_stop_turns > 0) {

      time_stop_turns--;

      if (user_monster->is_team_leader) user_monster->statuses.unk_sped_up_tracker = 1;
      user_monster->already_acted = false;
      user_monster->statuses.speed_stage = 5;

      for (uint8_t i = 0; i < 5; i++)
      {
        user_monster->statuses.speed_up_counters[i] = 10;
      }
      
      char messageBuffer[22];

      if (time_stop_turns == 0) {
        user_monster->statuses.unk_sped_up_tracker = 0;
        user_monster->already_acted = true;
        user_monster->statuses.speed_stage = 1;

        for (uint8_t i = 0; i < 5; i++)
        {
          user_monster->statuses.speed_up_counters[i] = 0;
        }

        LogMessage(time_stop_owner, "Time goes back to normal...", true);

        for (int i = 0; i < 5; i++) {
          if (knives[i] != NULL && knives_target != NULL) {
            AnimateItem(knives[i], knives_direction, knives_target->pixel_pos.x, knives_target->pixel_pos.y, 10 + 0xFFFF);
            knives[i]->pos.x = knives_target->pos.x;
            knives[i]->pos.y = knives_target->pos.y;
            //DUNGEON_PTR->n_items++; // this is important when placing the item
            
            struct move proj_move;
            InitMove(&proj_move, MOVE_PROJECTILE);
            knives[i]->type = ENTITY_NOTHING;
            DealDamageProjectile(time_stop_owner, knives_target, &proj_move, 12, 0x100, 11);

            knives[i] = NULL;
          }
        }

        time_stop_owner = NULL;
        knives_direction = DIR_NONE;
        knives_target = NULL;
        
      }
      else {
        if (time_stop_turns == 1) {
          LogMessage(time_stop_owner, "1 second left...", true);        
        }
        else {
          snprintf(messageBuffer, 22, "%d seconds left...", time_stop_turns);
          LogMessage(time_stop_owner, messageBuffer, true);
        }
      }


    }/*
    else {
      user_monster->statuses.unk_sped_up_tracker = 0;
      user_monster->already_acted = true;
      user_monster->statuses.speed_stage = 1;

      for (uint8_t i = 0; i < 5; i++)
      {
        user_monster->statuses.speed_up_counters[i] = 0;
      }

      LogMessage(time_stop_owner, "Time goes back to normal...", true);

      for (int i = 0; i < 5; i++) {
        if (knives[i] != NULL && knives_target != NULL) {
          AnimateItem(knives[i], knives_direction, knives_target->pixel_pos.x, knives_target->pixel_pos.y, 15);
          knives[i]->pos.x = knives_target->pos.x;
          knives[i]->pos.y = knives_target->pos.y;
          //DUNGEON_PTR->n_items++; // this is important when placing the item
          
          struct move proj_move;
          InitMove(&proj_move, MOVE_PROJECTILE);
          knives[i]->type = ENTITY_NOTHING;
          DealDamageProjectile(time_stop_owner, knives_target, &proj_move, 12, 0x100, 11);

          knives[i] = NULL;
        }
      }

      time_stop_owner = NULL;
      knives_direction = DIR_NONE;
      knives_target = NULL;*/
      
    }

  return IsFloorOver();
}

__attribute__((used)) void ClearTimeStopFieldsDungeonEnd() {
  time_stop_owner = NULL;
  time_stop_turns = 0;
  FreeLoadedAttackSpriteAndMore();
}

bool EnemyFractionalTurn(struct entity * entity) {
  EnemyEvolution(entity);
  RunMonsterAi(entity, 0);
  bool floor_over = HandleTimeStop();
  if (floor_over) return floor_over;
  ExecuteMonsterAction(entity);
  FUN_022ef9c8();
  TryForcedLoss(0);
  return IsFloorOver();
}

bool AllyFractionalTurn(struct entity * entity) {
  EnemyEvolution(entity);
  TryRestoreRoostTyping(entity, (struct entity *)0x1); // i think the second arg is supposed to be enum entity_type

  RunMonsterAi(entity, 0);
  bool floor_over = HandleTimeStop();
  if (floor_over || (entity == NULL)) return floor_over;
  ExecuteMonsterAction(entity);
  TryForcedLoss(0);
  floor_over = IsFloorOver();
  if (floor_over) return floor_over;

  return false;
}

__attribute__((used)) bool HandleTimeStopEnemy(struct entity * entity) {
  bool end_turn = EnemyFractionalTurn(entity);
  if (end_turn) return end_turn;

  if (DUNGEON_PTR->current_active_entity != time_stop_owner) return false;

  while (time_stop_turns > 0) {
    end_turn = EnemyFractionalTurn(entity);
    if (end_turn) return end_turn;
  }
  
  return false;
}

__attribute__((used)) void HandleTimeStopAlly(struct entity * entity) {
  bool end_turn = AllyFractionalTurn(entity);
  if (end_turn) return;

  if (DUNGEON_PTR->current_active_entity != time_stop_owner) return;

  while (time_stop_turns > 0) {
    end_turn = AllyFractionalTurn(entity);
    if (end_turn) return;
  }
}

__attribute__((used)) bool CheckForTimeStopOnAnimation(struct entity * entity) {
  struct monster * monster = (struct monster *)entity->info;

  return !(monster->statuses.freeze != 1 && monster->statuses.freeze != 6 && (entity == time_stop_owner || time_stop_turns == 0));
}
