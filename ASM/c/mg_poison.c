#include "mg_poison.h"
#include "text.h"
#include "audio.h"
#include "hud_colors.h"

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
    uint8_t         damage, damage_type;
    bool            critical_hit = mg_is_critical_hit();
    mg_difficulty_t difficulty = mg_get_difficulty();
    
    if(critical_hit) {
        switch(difficulty) {
            case EASY:
                damage = MG_ATTACK_DAMAGE_poison_easy_crit;
                break;

            case MEDIUM:
                damage = MG_ATTACK_DAMAGE_poison_medium_crit;
                break;

            case HARD:
                damage = MG_ATTACK_DAMAGE_poison_hard_crit;
                break;

            default:
                //Ignore
                break;
        }
        damage_type = MG_DAMAGE_TYPE_BIG_ATTACK;
    } else {
        switch(difficulty) {
            case EASY:
                damage = MG_ATTACK_DAMAGE_poison_easy;
                break;

            case MEDIUM:
                damage = MG_ATTACK_DAMAGE_poison_medium;
                break;

            case HARD:
                damage = MG_ATTACK_DAMAGE_poison_hard;
                break;

            default:
                //Ignore
                break;
        }
        damage_type = MG_DAMAGE_TYPE_MINOR_ATTACK;
    }

    z64_LinkDamage(&z64_game, (z64_link_t*)z64_link_addr, damage_type, 0, 0, 0);//DOTO: might need to fix this
    z64_file.energy     -= attack->damage;
    attack->hit_timer   = attack->hit_rate;
}

void mg_init_poison_attack(mg_attack_t* attack)
{
    mg_difficulty_t difficulty = mg_get_difficulty();
    bool critical_attack = attack->critical_attack;

    attack->type            = MG_ATTACK_POISON;
    attack->begin_attack    = mg_begin_poison_attack;
    attack->update_attack   = mg_update_poison_attack;
    attack->end_attack      = mg_end_poison_attack;
    
    switch(difficulty) {
        case EASY:
            attack->duration        = MG_ATTACK_DURATION_poison_easy;
            attack->time_remaining  = MG_ATTACK_DURATION_poison_easy;
            attack->hit_rate        = critical_attack ? MG_ATTACK_HIT_RATE_poison_easy_crit : MG_ATTACK_HIT_RATE_poison_easy;
            attack->hit_timer       = attack->hit_rate;
            attack->damage          = MG_ATTACK_DAMAGE_poison_easy;
            break;

        case MEDIUM:
            attack->duration        = MG_ATTACK_DURATION_poison_medium;
            attack->time_remaining  = MG_ATTACK_DURATION_poison_medium;
            attack->hit_rate        = critical_attack ? MG_ATTACK_HIT_RATE_poison_medium_crit : MG_ATTACK_HIT_RATE_poison_medium;
            attack->hit_timer       = attack->hit_rate;
            attack->damage          = MG_ATTACK_DAMAGE_poison_medium;
            break;

        case HARD:
            attack->duration        = MG_ATTACK_DURATION_poison_hard;
            attack->time_remaining  = MG_ATTACK_DURATION_poison_hard;
            attack->hit_rate        = critical_attack ? MG_ATTACK_HIT_RATE_poison_hard_crit : MG_ATTACK_HIT_RATE_poison_hard;
            attack->hit_timer       = attack->hit_rate;
            attack->damage          = MG_ATTACK_DAMAGE_poison_hard;
            break;

        default:
            //Ignore
            break;
    }
}

void mg_begin_poison_attack(mg_attack_t* attack)
{
    colorRGB16_t    black = {0, 0, 0};
    colorRGB16_t    dark_grey = {0x10, 0x10, 0x10};
    
    z64_Audio_PlaySoundGeneral(MG_SFX_ID_PHANTOM_GANON_LAUGH, 
                                &z64_SfxDefaultPos, 
                                4, 
                                &z64_SfxDefaultFreqAndVolScale, 
                                &z64_SfxDefaultFreqAndVolScale, 
                                &z64_SfxDefaultReverb);

    hud_override_heart_colour(ALL_HEART_TYPES, black);
    hud_override_button_colour(ALL_BUTTON_TYPES, dark_grey);
    hud_override_magic_colour(black);
    hud_override_rupee_colour(ALL_WALLET_TYPES, dark_grey);

    attack->state = MG_ATTACK_STATE_ATTACK_IN_PROGRESS;
    /*
    
        TODO: Write message to player code here
    
    */
}

void mg_update_poison_attack(mg_attack_t* attack)
{
    uint16_t time_remaining = attack->time_remaining;
    uint16_t timer          = attack->hit_timer;
    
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
            attack->hit_timer--;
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
    hud_reset_heart_colour(ALL_HEART_TYPES);
    hud_reset_button_colour(ALL_BUTTON_TYPES);
    hud_reset_magic_colour();
    hud_reset_rupee_colour(ALL_WALLET_TYPES);
    attack->state = MG_ATTACK_STATE_ATTACK_NOT_CHOSEN;
}