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
#define MG_ATTACK_HIT_RATE_poison_easy      SECONDS_TO_FRAMES(5)//20 TODO:fix this
#define MG_ATTACK_HIT_RATE_poison_medium    SECONDS_TO_FRAMES(15)
#define MG_ATTACK_HIT_RATE_poison_hard      SECONDS_TO_FRAMES(15)

/*
    Critical Attack Rate Timers
*/
#define MG_ATTACK_HIT_RATE_poison_easy_crit     SECONDS_TO_FRAMES(15)
#define MG_ATTACK_HIT_RATE_poison_medium_crit   SECONDS_TO_FRAMES(10)
#define MG_ATTACK_HIT_RATE_poison_hard_crit     SECONDS_TO_FRAMES(10)

/*
    Attack Damage
*/
#define MG_ATTACK_DAMAGE_poison_easy    4
#define MG_ATTACK_DAMAGE_poison_medium  4
#define MG_ATTACK_DAMAGE_poison_hard    8

/*
    Critical Attack Damage
*/
#define MG_ATTACK_DAMAGE_poison_easy_crit       8
#define MG_ATTACK_DAMAGE_poison_medium_crit     8
#define MG_ATTACK_DAMAGE_poison_hard_crit       16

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