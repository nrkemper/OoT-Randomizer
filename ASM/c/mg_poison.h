#ifndef __MG_POISON_H__
#define __MG_POISON_H__

#include "masterganon.h"

/*
    Attack Duration Timers
*/
#define MG_ATTACK_DURATION_poison_easy      MINUTES_TO_FRAMES(2)
#define MG_ATTACK_DURATION_poison_medium    MINUTES_TO_FRAMES(3)
#define MG_ATTACK_DURATION_poison_hard      MINUTES_TO_FRAMES(5)

/*
    Attack Hit Rate Timers
*/
#define MG_ATTACK_HIT_RATE_poison_easy      SECONDS_TO_FRAMES(20)
#define MG_ATTACK_HIT_RATE_poison_medium    SECONDS_TO_FRAMES(15)
#define MG_ATTACK_HIT_RATE_poison_hard      SECONDS_TO_FRAMES(15)

/*
    Attack Damage
*/
#define MG_ATTACK_DAMAGE_poison_easy    16//4
#define MG_ATTACK_DAMAGE_poison_medium  4
#define MG_ATTACK_DAMAGE_poison_hard    8

/*
    Critical Hit Percentages
*/
#define MG_ATTACK_CRIT_HIT_PERCENT_poison_easy          5
#define MG_ATTACK_CRIT_HIT_PERCENT_poison_medium        10
#define MG_ATTACK_CRIT_HIT_PERCENT_poison_hard          15                  


void mg_init_poison_attack(mg_attack_t* attack);
static void mg_begin_poison_attack(mg_attack_t* attack);
static void mg_update_poison_attack(mg_attack_t* attack);
static void mg_end_poison_attack(mg_attack_t* attack);

#endif