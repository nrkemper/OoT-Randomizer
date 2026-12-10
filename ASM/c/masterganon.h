#ifndef __MASTER_GANON_H__
#define __MASTER_GANON_H__
#pragma once

#include <stdint.h>
#include "rng.h"

#define MG_DEBUG                  //uncomment this to begin debug mode
#define MG_DEBUG_FORCE_POISON
//#define MG_DEBUG_FORCE_STEAL_ITEMS

/*
    Time to Frame Conversion Macros
*/
#define OOT_FRAME_RATE  20
#define SECONDS_TO_FRAMES(s)    (s * OOT_FRAME_RATE)
#define MINUTES_TO_FRAMES(m)    (m * 60 * OOT_FRAME_RATE)

/*
    Next Attack Timers
*/
#if defined(MG_DEBUG)
#   define MG_NEXT_ATTACK_TIMER_easy_min       MINUTES_TO_FRAMES(1)//5
#   define MG_NEXT_ATTACK_TIMER_easy_max       MINUTES_TO_FRAMES(2)//8
#   define MG_NEXT_ATTACK_TIMER_easy_crit      MINUTES_TO_FRAMES(1)//3
#else
#   define MG_NEXT_ATTACK_TIMER_easy_min       MINUTES_TO_FRAMES(5)//5
#   define MG_NEXT_ATTACK_TIMER_easy_max       MINUTES_TO_FRAMES(8)//8
#   define MG_NEXT_ATTACK_TIMER_easy_crit      MINUTES_TO_FRAMES(3)//3
#endif
#define MG_NEXT_ATTACK_TIMER_medium_min     MINUTES_TO_FRAMES(3)
#define MG_NEXT_ATTACK_TIMER_medium_max     MINUTES_TO_FRAMES(5)
#define MG_NEXT_ATTACK_TIMER_medium_crit    MINUTES_TO_FRAMES(2)
#define MG_NEXT_ATTACK_TIMER_hard_min       MINUTES_TO_FRAMES(2)
#define MG_NEXT_ATTACK_TIMER_hard_max       MINUTES_TO_FRAMES(4)
#define MG_NEXT_ATTACK_TIMER_hard_crit      MINUTES_TO_FRAMES(1)

/*
    Next Attack Crit Percentages
*/
#define MG_NEXT_ATTACK_TIMER_easy_crit_percent      5
#define MG_NEXT_ATTACK_TIMER_medium_crit_percent    10
#define MG_NEXT_ATTACK_TIMER_hard_crit_percent      15

/*
    SFX IDs
*/
#define MG_SFX_ID_PHANTOM_GANON_LAUGH   (0x30B0|0x0800) //Creepy laugh
#define MG_SFX_ID_GANONDORF_LAUGH       (0x31D6|0x0800) //Ganondorf cynical laugh
#define MG_SFX_ID_GANONDORF_LAUGH2      (0x31C7|0x0800) //Ganondorf Maniacal Laughing
#define MG_SFX_ID_GANONDORF_RESTORE     (0x31CF|0x0800) //Hearty HA! from Ganondorf when he recovers
#define MG_SFX_ID_GANONDORF_GROAN       (0x31D5|0x0800) //Ganondorf angry groan
#define MG_SFX_ID_IRON_KNUCKLE_WAKE_UP  (0x31C2|0x0800) //The groan when an iron knuckle wakes up

/*
    Damage Types
*/
#define MG_DAMAGE_TYPE_MINOR_ATTACK     0   //0 minor attack
#define MG_DAMAGE_TYPE_BIG_ATTACK       1   //1 big attack. Knocks Link back
#define MG_DAMAGE_TYPE_MINOR_ATTACK2    2   //2 minor attack. Knocks Link back
#define MG_DAMAGE_TYPE_FREEZE           3   //3 freeze link
#define MG_DAMAGE_TYPE_ELECTROCUTE      4   //4 electrocute Link

typedef enum mg_difficulty_e {
    NONE,
    EASY,
    MEDIUM,
    HARD
} mg_difficulty_t;

typedef enum mg_attack_type_e {
    MG_ATTACK_NONE,
    MG_ATTACK_POISON,
    MG_ATTACK_FIREBALL,
    MG_ATTACK_LIGHTNING,
    MG_ATTACK_SANDSTORM,
    MG_ATTACK_SPAWN_ENEMIES,
    MG_ATTACK_STEAL_ITEMS,
    MG_ATTACK_TOGGLE_FLAGS,
    MG_ATTACK_FREEZE,
    MG_ATTACK_BURN,
    MG_ATTACK_GRAB,
    MG_ATTACK_WARP,
    MG_ATTACK_SLOW,
    MG_ATTACK_MIND_CONTROL,
    MG_ATTACK_DISABLE_ABILITY,
    MG_ATTACK_REDUCE_DAMAGE,
    MG_ATTACK_REDUCE_DEFENSE,
    MG_ATTACK_INCREASE_MANA_USAGE,
    MG_ATTACK_INSANE_MODE,
    MG_ATTACK_CUCCO_ATTACK,
    MG_ATTACK_DEADHAND_GRAB,
    MG_ATTACK_CHANGE_AGE,
    MG_ATTACK_RANDOMIZE_ENTRANCES
}mg_attack_type_t ;
#define MG_TOTAL_NUMBER_OF_ATTACKS  22  //set this to the total number of different attacks


typedef enum mg_attack_state_e {
    MG_ATTACK_STATE_ATTACK_NOT_CHOSEN,
    MG_ATTACK_STATE_ATTACK_CHOSEN,
    MG_ATTACK_STATE_ATTACK_IN_PROGRESS,
}mg_attack_state_t;

typedef struct mg_attack_s mg_attack_t;

typedef struct mg_attack_s {
    mg_attack_type_t    type;
    mg_attack_state_t   state;
    int32_t             attack_start_timer;     //timer to begin attack
    uint16_t            duration;               //total duration of attack
    int16_t             time_remaining;         //time left in attack
    uint16_t            hit_rate;               //rate attack happens
    int16_t             hit_timer;              //timer for next hit
    uint8_t             damage;                 //Damage per hit
    bool                critical_attack;        //whether the attack is critical
    bool                killed_link;
    void (*begin_attack)(mg_attack_t* attack);
    void (*update_attack)(mg_attack_t* attack);
    void (*end_attack)(mg_attack_t* attack);
} mg_attack_t;

typedef struct master_ganon_s {
    mg_difficulty_t     difficulty;
    mg_attack_t         current_attack;
    uint8_t             visited_maps;
} master_ganon_t;

void mg_set_difficulty (mg_difficulty_t difficulty);
mg_difficulty_t mg_get_difficulty ();
mg_attack_state_t mg_get_state();
mg_attack_type_t mg_get_current_attack_type();
void mg_init();
void mg_update();
bool mg_is_critical_hit();

#endif