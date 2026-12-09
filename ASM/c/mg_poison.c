#include "mg_poison.h"
#include "text.h"//remove this
#include "audio.h"

void mg_update_lighting(colorRGB16_t colour) 
{
    z64_game.lighting.ambient[0] = colour.r;
    z64_game.lighting.ambient[1] = colour.g;
    z64_game.lighting.ambient[2] = colour.b;
    

    z64_light_node_t*   light = z64_game.lighting.light_list;

    while(light) {
        light->light->lightn.light1.col[0] = colour.r;
        light->light->lightn.light1.col[1] = colour.g;
        light->light->lightn.light1.col[2] = colour.b;

        
        light->light->lightn.light2.col[0] = colour.r;
        light->light->lightn.light2.col[1] = colour.g;
        light->light->lightn.light2.col[2] = colour.b;
        light = light->next;
    }
}

void mg_poison_hit_link(mg_attack_t* attack)
{
    uint32_t    v, percent;
    uint8_t     damage, damage_type;
    mg_difficulty_t difficulty = mg_get_difficulty();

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
        
    } else {

    }
    
    z64_LinkDamage(&z64_game, (z64_link_t*)z64_link_addr, 0, 0, 0, 0);//DOTO: might need to fix this
    //0 minor attack
    //1 big attack. Knocks Link back
    //2 minor attack
    //3 freeze link
    //4 electrocute Link
    z64_file.energy -= attack->damage;
    attack->next_hit_timer = attack->rate;
}

void mg_init_poison_attack(mg_attack_t* attack)
{
    mg_difficulty_t difficulty = mg_get_difficulty();

    attack->type            = MG_ATTACK_POISON;
    attack->begin_attack    = mg_begin_poison_attack;
    attack->update_attack   = mg_update_poison_attack;
    attack->end_attack      = mg_end_poison_attack;
    
    switch(difficulty) {
        case EASY:
            attack->duration        = MG_ATTACK_DURATION_poison_easy;
            attack->time_remaining  = MG_ATTACK_DURATION_poison_easy;
            attack->rate            = MG_ATTACK_HIT_RATE_poison_easy;
            attack->next_hit_timer  = MG_ATTACK_HIT_RATE_poison_easy;
            attack->damage          = MG_ATTACK_DAMAGE_poison_easy;
            break;

        case MEDIUM:
            attack->duration        = MG_ATTACK_DURATION_poison_medium;
            attack->time_remaining  = MG_ATTACK_DURATION_poison_medium;
            attack->rate            = MG_ATTACK_HIT_RATE_poison_medium;
            attack->next_hit_timer  = MG_ATTACK_HIT_RATE_poison_medium;
            attack->damage          = MG_ATTACK_DAMAGE_poison_medium;
            break;

        case HARD:
            attack->duration        = MG_ATTACK_DURATION_poison_hard;
            attack->time_remaining  = MG_ATTACK_DURATION_poison_hard;
            attack->rate            = MG_ATTACK_HIT_RATE_poison_hard;
            attack->next_hit_timer  = MG_ATTACK_HIT_RATE_poison_hard;
            attack->damage          = MG_ATTACK_DAMAGE_poison_hard;
            break;

        default:
            break;
    }
}

void mg_begin_poison_attack(mg_attack_t* attack)
{
    //PlaySFX(MG_SFX_ID_PHANTOM_GANON_LAUGH);
    /*
    z64_Audio_PlaySoundGeneral(NA_SE_SY_CURSOR, 
    &z64_SfxDefaultPos, 
    4, 
    &z64_SfxDefaultFreqAndVolScale,                             
    &z64_SfxDefaultFreqAndVolScale, 
    &z64_SfxDefaultReverb);
    */
    z64_Audio_PlaySoundGeneral(MG_SFX_ID_PHANTOM_GANON_LAUGH, 
                                &z64_SfxDefaultPos, 
                                4, 
                                &z64_SfxDefaultFreqAndVolScale, 
                                &z64_SfxDefaultFreqAndVolScale, 
                                &z64_SfxDefaultReverb);

    attack->state = MG_ATTACK_STATE_ATTACK_IN_PROGRESS;
    /*
    
        Write message to player code here
    
    */
}

void mg_update_poison_attack(mg_attack_t* attack)
{
    uint16_t time_remaining = attack->time_remaining;
    uint16_t timer          = attack->next_hit_timer;
    
    /*
        For testing
    
    */
    colorRGB16_t colour;
    colour.r = 0x8888;
    colour.g= 0x0000;
    colour.b = 0x8888;
    mg_update_lighting(colour);

    /*
        End Testing
    
    */


    if (z64_link.common.health == 0) {
        attack->killed_link = true;
        attack->end_attack(attack);
    }
    else if (time_remaining > 0) {
        if (timer > 0) {
            attack->next_hit_timer--;
        }
        else{
            mg_poison_hit_link(attack);
        }
        attack->time_remaining--;
    }
    else if (time_remaining <= 0) {
        attack->end_attack(attack);
    }
    //check if Link's dead
}

void mg_end_poison_attack(mg_attack_t* attack)
{
    if (attack->killed_link) {
        PlaySFX(MG_SFX_ID_GANON_LAUGH);
    }
    else {
    z64_Audio_PlaySoundGeneral(MG_SFX_IF_IRON_KNUCKLE_WAKE_UP, 
                                &z64_SfxDefaultPos, 
                                4, 
                                &z64_SfxDefaultFreqAndVolScale, 
                                &z64_SfxDefaultFreqAndVolScale, 
                                &z64_SfxDefaultReverb);
    }
    attack->state = MG_ATTACK_STATE_ATTACK_NOT_CHOSEN;
}