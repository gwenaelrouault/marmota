#include "marmota_assets_db.h"
#include "sqlite3.h"
#include <string.h>

int marmota_open_db_f(const char *db_filename, int flags, MarmotaAssetsDatabase **assets_db) {
    MarmotaAssetsDatabase *marmotaDB = (MarmotaAssetsDatabase *) malloc(sizeof(MarmotaAssetsDatabase));
    if (marmotaDB == NULL) {
        return MARMOTA_DB_MEMORY_ERROR;
    }
    marmotaDB->db = NULL;
    marmotaDB->filename = NULL;
    marmotaDB->sprites = NULL;
    marmotaDB->sprites_nb = 0;
    marmotaDB->sprites_size = 0;

    sqlite3_open_v2(db_filename, &marmotaDB->db, flags, NULL);
    if (marmotaDB->db == NULL) {
        marmota_close_db(marmotaDB);
        return MARMOTA_DB_OPEN_ERROR;
    }
    char *error;
    const char *sql = "PRAGMA foreign_keys = ON;";
    const int rc = sqlite3_exec(marmotaDB->db, sql, NULL, 0, &error);
    if (rc != SQLITE_OK) {
        marmota_close_db(marmotaDB);
        return MARMOTA_DB_QUERY_ERROR;
    }
    const char *filename = malloc(strlen(db_filename) + 1);
    if (filename == NULL) {
        marmota_close_db(marmotaDB);
        return MARMOTA_DB_MEMORY_ERROR;
    }
    marmotaDB->filename = filename;
    *assets_db = marmotaDB;
    return MARMOTA_DB_OK;
}

int marmota_open_db(const char *db_filename, MarmotaAssetsDatabase **assets_db) {
    return marmota_open_db_f(db_filename, SQLITE_OPEN_READONLY, assets_db);
}

int marmota_close_db(MarmotaAssetsDatabase *db) {
    if (db != NULL) {
        if (db->db != NULL) {
            sqlite3_close_v2(db->db);
        }
        if (db->sprites != NULL) {
            free(db->sprites);
        }
        if (db->filename != NULL) {
            free((void *) db->filename);
        }
        free(db);
        return MARMOTA_DB_OK;
    }
    return MARMOTA_DB_NOT_EXISTS;
}

MarmotaLevel *marmota_load_level(const MarmotaAssetsDatabase *db, const char *level_name) {
    return NULL;
}
