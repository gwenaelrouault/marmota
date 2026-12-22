#pragma once

#include "marmota_levels.h"
#include "log/marmota_logger.h"
#include "marmota_sprites.h"
#include "sqlite3.h"
#include <stdio.h>
#include <stdlib.h>


#ifdef __cplusplus
extern "C" {
#endif

#define MARMOTA_DB_OK               0
#define MARMOTA_DB_MEMORY_ERROR     (-1)
#define MARMOTA_DB_OPEN_ERROR       (-2)
#define MARMOTA_DB_OPEN_TBL_ERROR   (-3)
#define MARMOTA_DB_QUERY_ERROR      (-4)
#define MARMOTA_DB_NOT_EXISTS       (-5)

typedef struct 
{
    const char* filename;
    sqlite3 *db;
    MarmotaSpritePtr* sprites;
    int sprites_nb;
    int sprites_size;
} MarmotaAssetsDatabase;

int marmota_open_db_f(const char* db_filename, int flags, MarmotaAssetsDatabase** assets_db);

int marmota_open_db(const char* db_filename, MarmotaAssetsDatabase** assets_db);

int marmota_close_db(MarmotaAssetsDatabase* db);

MarmotaLevel* marmota_load_level(const MarmotaAssetsDatabase* db, const char* level_name);

#ifdef __cplusplus
}
#endif