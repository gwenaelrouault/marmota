#pragma once

#include "marmota_assets_db.h"

#ifdef __cplusplus
extern "C" {
#endif

int marmota_open_db_w(const char *db_filename, int nb_sprites, MarmotaAssetsDatabase **db);

int marmota_db_create_sprite(const char* name, MarmotaAssetsDatabase *db);

int marmota_create_sprite(MarmotaAssetsDatabase *db, const char *sprite_name);

int marmota_create_sprite_state(MarmotaAssetsDatabase *db, int sprite_id, const char* state_name);

#ifdef __cplusplus
}
#endif