#ifndef AUDIO_H
#define AUDIO_H

#include <stdint.h>

typedef struct {
    float x, y, z;
} Vec3f; // move this if needed elsewhere

extern Vec3f z64_SfxDefaultPos;
extern float z64_SfxDefaultFreqAndVolScale;
extern uint8_t z64_SfxDefaultReverb;

void Audio_InitAudioQueue();
void Audio_UpdateAudioQueue();
void Audio_PlaySoundDelayed(uint16_t sfx_id, uint8_t seconds);
void Audio_PlaySoundGeneralDelayed(uint16_t sfxId, 
                                    void* pos, 
                                    uint8_t token, 
                                    float* freqScale, 
                                    float* a4, 
                                    uint8_t* reverbAdd, 
                                    uint8_t seconds);

#endif //AUDIO_H
