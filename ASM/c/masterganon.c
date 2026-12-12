#include "masterganon.h"
#include "z64.h"
#include "mg_poison.h"
#include "text.h"

static master_ganon_t   ganon;

static void mg_choose_next_attack();
static void mg_set_attack_is_critical();
static void mg_set_next_attack_timer();
static void mg_begin_attack();
static void mg_update_attack();
static void mg_end_attack();
static void mg_reset_attack();
static void mg_draw_debug();

/*  Set Difficulty  */
void mg_set_difficulty (mg_difficulty_t difficulty) {
    ganon.difficulty = difficulty;
}

/*  
    Getter Functions
*/
/*  Get Difficulty  */
mg_difficulty_t mg_get_difficulty () {
    return ganon.difficulty;
}

/*  Get Attack State    */
mg_attack_state_t mg_get_state() {
    return ganon.current_attack.state;
}

/*  Get Current Attack Type */
mg_attack_type_t mg_get_current_attack_type() {
    return ganon.current_attack.type;
}

/*  Init    */
void mg_init() {
    z64_bzero(&ganon, sizeof(master_ganon_t));
    ganon.difficulty = EASY;//TODO: replace this with command args
    mg_choose_next_attack(&ganon.current_attack);
    mg_set_next_attack_timer();
}

/*  Update  */
void mg_update() {
    mg_attack_state_t   state = ganon.current_attack.state;

#if defined (MG_DEBUG)
    //mg_draw_debug();
#endif

    if (state == MG_ATTACK_STATE_ATTACK_IN_PROGRESS) {
        ganon.current_attack.update_attack(&ganon.current_attack);
    }
    else {
        if (state == MG_ATTACK_STATE_ATTACK_CHOSEN) {//attack chosen but not begun yet
            uint32_t timer = ganon.current_attack.attack_start_timer;
            if (timer > 0) {
                ganon.current_attack.attack_start_timer--;
            } else{
                ganon.current_attack.begin_attack(&ganon.current_attack);
            }
        }
        else {//Attack not yet chosen
            mg_choose_next_attack();
            mg_set_next_attack_timer();
        }
    }
}

#if defined (MG_DEBUG)

    #if defined (MG_DEBUG_FORCE_POISON)
    void mg_choose_next_attack()
    {
        mg_set_attack_is_critical();
        mg_init_poison_attack(&ganon.current_attack);
        ganon.current_attack.state = MG_ATTACK_STATE_ATTACK_CHOSEN;
    }
    #endif

#else

/*  Choose Next Attack  */
void mg_choose_next_attack()
{
    mg_attack_type_t    chosen_attack = Seeded_Rand_Next() % MG_TOTAL_NUMBER_OF_ATTACKS;
    mg_set_attack_is_critical();

    switch(chosen_attack) {
        case MG_ATTACK_POISON:
            mg_init_poison_attack(&ganon.current_attack);
            break;

        case MG_ATTACK_FIREBALL:
            break;

        case MG_ATTACK_LIGHTNING:
            break;

        case MG_ATTACK_SANDSTORM:
            break;

        case MG_ATTACK_SPAWN_ENEMIES:
            break;

        case MG_ATTACK_STEAL_ITEMS:
            break;

        case MG_ATTACK_TOGGLE_FLAGS:
            break;

        case MG_ATTACK_FREEZE:
            break;

        case MG_ATTACK_BURN:
            break;

        case MG_ATTACK_GRAB:
            break;

        case MG_ATTACK_WARP:
            break;

        case MG_ATTACK_SLOW:
            break;

        case MG_ATTACK_MIND_CONTROL:
            break;

        case MG_ATTACK_DISABLE_ABILITY:
            break;

        case MG_ATTACK_REDUCE_DAMAGE:
            break;

        case MG_ATTACK_REDUCE_DEFENSE:
            break;

        case MG_ATTACK_INCREASE_MANA_USAGE:
            break;

        case MG_ATTACK_INSANE_MODE:
            break;

        case MG_ATTACK_CUCCO_ATTACK:
            break;

        case MG_ATTACK_DEADHAND_GRAB:
            break;

        case MG_ATTACK_CHANGE_AGE:
            break;

        case MG_ATTACK_RANDOMIZE_ENTRANCES:
            break;

        case MG_ATTACK_NONE:
        default:
            //Ignore
            break;
    }

    ganon.current_attack.state = MG_ATTACK_STATE_ATTACK_CHOSEN;
}
#endif

/*  Set Attack is Critical*/
void mg_set_attack_is_critical() {
    mg_difficulty_t     difficulty = ganon.difficulty;
    uint32_t            v, crit_percent;

    switch(difficulty) {
            case EASY:
                crit_percent = MG_ATTACK_CRIT_HIT_PERCENT_poison_easy;
                break;

            case MEDIUM:
                crit_percent = MG_ATTACK_CRIT_HIT_PERCENT_poison_medium;
                break;

            case HARD:
                crit_percent = MG_ATTACK_CRIT_HIT_PERCENT_poison_hard;
                break;

            default:
                //Ignore
                break;
        } 

    v = Seeded_Rand_Next() % (100 / crit_percent);
    if(v == 0) {//If a critical attack
        ganon.current_attack.critical_attack = true;
    } else {
        ganon.current_attack.critical_attack = false;
    }
}

/*  
    Set Next Attack Timer   

*/
void mg_set_next_attack_timer() {
    mg_difficulty_t     difficulty = ganon.difficulty;
    uint32_t            min, max;
    uint32_t*           timer = &ganon.current_attack.attack_start_timer;
    bool                critical_attack = ganon.current_attack.critical_attack;

    if(critical_attack) {
        min = 0;

        switch(difficulty) {
            case EASY:
                max = MG_NEXT_ATTACK_TIMER_easy_crit;
                break;

            case MEDIUM:
                max = MG_NEXT_ATTACK_TIMER_medium_crit;
                break;

            case HARD:
                max = MG_NEXT_ATTACK_TIMER_hard_crit;
                break;

            default:
                //Ignore
                break;
        } 
    } else {

        switch (difficulty) {
            case EASY:
                min = MG_NEXT_ATTACK_TIMER_easy_min;
                max = MG_NEXT_ATTACK_TIMER_easy_max;
                break;

            case MEDIUM:
                min = MG_NEXT_ATTACK_TIMER_medium_min;
                max = MG_NEXT_ATTACK_TIMER_medium_max;
                break;

            case HARD:
                min = MG_NEXT_ATTACK_TIMER_hard_min;
                max = MG_NEXT_ATTACK_TIMER_hard_max;
                break;

            default:
                break;
        }
    }
    
    *timer = Seeded_Rand_Next() % (max - min + 1) + min;
}

/*  Begin Attack    */
void mg_begin_attack() {
    ganon.current_attack.begin_attack(&ganon.current_attack);
}

/*  Update Attack   */
void mg_update_attack() {
    ganon.current_attack.update_attack(&ganon.current_attack);
}

/*  End Attack  */
void mg_end_attack() {
    ganon.current_attack.end_attack(&ganon.current_attack);
}

/*  Reset Attack    */
void mg_reset_attack() {
    ganon.current_attack.state = MG_ATTACK_STATE_ATTACK_NOT_CHOSEN;
}

/*
    FIXME: debug menu needs to be better
    TODO: debug menu
*/
void mg_draw_debug() {
    char buffer[250];
    sprintf(buffer, "Attack Timer: %d", ganon.current_attack.attack_start_timer);

    text_print(&z64_ctxt.gfx->overlay, buffer, 5, 5);
    sprintf(buffer, "Attack State: %d", ganon.current_attack.state);
    text_print(&z64_ctxt.gfx->overlay, buffer, 5, 20);
    sprintf(buffer, "Hit Timer: %d", ganon.current_attack.hit_timer);
    text_print(&z64_ctxt.gfx->overlay, buffer, 5, 35);
    /*sprintf(buffer, "Damage: %d", ganon.current_attack.damage);
    text_print(&z64_ctxt.gfx->overlay, buffer, 5, 50);*/
    sprintf(buffer, "Duration: %d", ganon.current_attack.duration);
    text_print(&z64_ctxt.gfx->overlay, buffer, 5, 65);
    /*sprintf(buffer, "Health: %d", z64_file.energy);
    text_print(&z64_ctxt.gfx->overlay, buffer, 5, 80);*/
}

/*  Is Critical Hit */
bool mg_is_critical_hit() {
mg_difficulty_t difficulty = mg_get_difficulty();
    uint32_t    v, percent;
    bool        critical_hit = false;

    switch(difficulty) {
        case EASY:
            percent = MG_ATTACK_CRIT_HIT_PERCENT_poison_easy;
            break;

        case MEDIUM:
            percent = MG_ATTACK_CRIT_HIT_PERCENT_poison_medium;
            break;

        case HARD:
            percent = MG_ATTACK_CRIT_HIT_PERCENT_poison_hard;
            break;

        default:
            break;
    }

    v = Seeded_Rand_Next() % (100 / percent);
    if(v == 0) {
      critical_hit = true;  
    } 
    
    return critical_hit;
}