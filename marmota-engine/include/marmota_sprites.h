#pragma once

#ifdef __cplusplus
extern "C" {
#endif


typedef struct {
    int count_frames;
} MarmotaSpriteState;

typedef struct {
    int count_states;
    MarmotaSpriteState* states;
} MarmotaSprite;

typedef MarmotaSprite* MarmotaSpritePtr;

#ifdef __cplusplus
}
#endif