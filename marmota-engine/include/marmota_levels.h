#pragma once

#include "marmota_sprites.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    int count_sprites;
    MarmotaSprite* sprites;
} MarmotaLevel;

#ifdef __cplusplus
}
#endif