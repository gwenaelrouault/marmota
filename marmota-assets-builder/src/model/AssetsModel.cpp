#include "AssetsModel.h"

#include "marmota_assets_db_writer.h"

AssetsModel::AssetsModel(const string& db_name, int count_assets) : _db(nullptr) {
    marmota_open_db_w(db_name.c_str(), count_assets, &_db);
}

AssetsModel::~AssetsModel() {
    marmota_close_db(_db);
}

void AssetsModel::info(const string &msg) {
    _mutex.lock();
    _info.push_back(msg);
    _mutex.unlock();
}

void AssetsModel::get_info(vector<string> &info) {
    _mutex.lock();
    info.clear();
    info = _info;
    _mutex.unlock();
}


