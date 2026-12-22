#include "AssetsModel.h"

AssetsModel::AssetsModel() : _db(nullptr) {
}

AssetsModel::~AssetsModel() = default;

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


