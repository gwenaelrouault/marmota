#pragma once

#include "marmota_assets_db.h"

#ifdef __cplusplus
extern "C" {
#endif

int marmota_open_db_w(const char *db_filename, int nb_sprites, MarmotaAssetsDatabase **db);

#ifdef __cplusplus
}
#endif