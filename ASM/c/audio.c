#include "audio.h"
#include "z64.h"
#include "util.h"

typedef struct sfx_node_s {
    uint16_t            sfx_id;
    void*               pos;
    uint8_t             token;
    float*              freq_scale;
    float*              a4;
    uint8_t*            reverb_add;
    uint32_t            timer;
} sfx_node_t;

#define SFX_AUDIO_QUEUE_MAX     10//max number of nodes allowed in the queue

typedef struct sfx_queue_s {
    uint8_t     num_nodes;
    sfx_node_t  nodes[SFX_AUDIO_QUEUE_MAX];
} sfx_queue_t;

static sfx_queue_t      sfx_queue;

static void Audio_QueueAudio(uint16_t sfx_id, uint16_t seconds);
static void Audio_RemoveAudioFromQueue(int i);

/*  Init Audio Queue    */
void Audio_InitAudioQueue() {
    z64_bzero(&sfx_queue, sizeof(sfx_queue_t));
}

/*  Update Audio Queue  */
void Audio_UpdateAudioQueue() {
    uint8_t     i, num_nodes = sfx_queue.num_nodes;
    sfx_node_t* node_ptr;
    for(i=0; i<num_nodes; i++){
        node_ptr = &sfx_queue.nodes[i];
        if(node_ptr->timer >= 0) {
            node_ptr->timer--;
        } else {
            z64_Audio_PlaySoundGeneral(node_ptr->sfx_id,
                                        node_ptr->pos,
                                        node_ptr->token,
                                        node_ptr->freq_scale,
                                        node_ptr->a4,
                                        node_ptr->reverb_add);
        }
    }
}

/*  Play Sound Delayed  */
void Audio_PlaySoundDelayed(uint16_t sfx_id, uint8_t seconds) {
    Audio_QueueAudio(sfx_id, NULL, 0, NULL, NULL, NULL, seconds);
}

void Audio_PlaySoundGeneralDelayed(uint16_t sfxId, void* pos, uint8_t token, float* freqScale, 
                                    float* a4, 
                                    uint8_t* reverbAdd, 
                                    uint8_t seconds) {
    Audio_QueueAudio(sfxId, pos, token, freqScale, a4, reverbAdd, seconds);
}

void Audio_QueueAudio(uint16_t sfxId, 
                        void* pos, 
                        uint8_t token, 
                        float* freqScale, 
                        float* a4, 
                        uint8_t* reverbAdd, 
                        uint8_t seconds) 
{
    uint8_t     num_nodes = sfx_queue.num_nodes;
    if(num_nodes >= SFX_AUDIO_QUEUE_MAX)
        return;

    sfx_queue.nodes[num_nodes].sfx_id   = sfxId;
    sfx_queue.nodes[num_nodes].timer    = SECONDS_TO_FRAMES(seconds);
    sfx_queue.num_nodes++;
}

void Audio_RemoveAudioFromQueue(int i) {
    uint8_t num_nodes = sfx_queue.num_nodes;
    if(i > num_nodes)
        return;

    for(i; i+1 < num_nodes; i++) {
        sfx_queue.nodes[i] = sfx_queue.nodes[i+1];
    }
    z64_bzero(&sfx_queue.nodes[num_nodes], sizeof(sfx_node_t));
    sfx_queue.num_nodes--;
}