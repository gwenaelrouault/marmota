#ifndef MARMOTA_ASSETS_BUILDER_ASSETSMODEL_H
#define MARMOTA_ASSETS_BUILDER_ASSETSMODEL_H

#include "marmota_assets_db.h"
#include <mutex>
#include <string>
#include <vector>

using namespace std;

class AssetsModel {
    public:
    AssetsModel(const string& db_name, int count_assets);
    ~AssetsModel();

    void info(const string& msg);
    void get_info(vector<string>& info);

    void create_database();
private:
    mutex _mutex;
    MarmotaAssetsDatabase* _db;
    vector<string> _info;
};


#endif //MARMOTA_ASSETS_BUILDER_ASSETSMODEL_H
