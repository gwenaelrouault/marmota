#include "marmota_assets_db_writer.h"

#define MARMOTA_SPRITES_DEFAULT_SIZE 10

static int marmota_create_table_sprites(const MarmotaAssetsDatabase *db) {
    char *error;
    const char *sql = "CREATE TABLE IF NOT EXISTS SPRITES("
            "ID INT PRIMARY KEY AUTOINCREMENT,"
            "NAME TEXT NOT NULL)";
    const int rc = sqlite3_exec(db->db, sql, NULL, 0, &error);
    if (rc != SQLITE_OK) {
        return MARMOTA_DB_QUERY_ERROR;
    }
    return MARMOTA_DB_OK;
}

static int marmota_create_table_states(const MarmotaAssetsDatabase *db) {
    char *error;
    const char *sql = "CREATE TABLE IF NOT EXISTS STATES("
            "ID INT PRIMARY KEY AUTOINCREMENT,"
            "FOREIGN KEY(SPRITE_ID) REFERENCES SPRITES,"
            "NAME TEXT NOT NULL,"
            "WIDTH INT,"
            "HEIGHT INT,"
            "IMG BLOB NOT NULL,"
            "LOOP INT)";
    const int rc = sqlite3_exec(db->db, sql, NULL, 0, &error);
    if (rc != SQLITE_OK) {
        return MARMOTA_DB_QUERY_ERROR;
    }
    return MARMOTA_DB_OK;
}

int marmota_open_db_w(const char *db_filename, int nb_sprites, MarmotaAssetsDatabase **db) {
    int ret = marmota_open_db_f(db_filename, SQLITE_OPEN_READWRITE | SQLITE_OPEN_CREATE, db);
    if (ret == MARMOTA_DB_OK) {
        ret = marmota_create_table_sprites(*db);
        if (ret == MARMOTA_DB_OK) {
            ret = marmota_create_table_states(*db);
            if (ret == MARMOTA_DB_OK) {
                (*db)->sprites = (MarmotaSpritePtr *) malloc(sizeof(MarmotaSpritePtr) * nb_sprites);
                if ((*db)->sprites != NULL) {
                    (*db)->sprites_nb = nb_sprites;
                }
            }
        }
    }
    if (ret != MARMOTA_DB_OK) {
        marmota_close_db(*db);
    }
    return ret;
}



int marmota_create_sprite(MarmotaAssetsDatabase *db, const char *sprite_name) {
    return MARMOTA_DB_OK;
}

int marmota_create_sprite_state(MarmotaAssetsDatabase *db, int sprite_id, const char *state_name) {
    return MARMOTA_DB_OK;
}
