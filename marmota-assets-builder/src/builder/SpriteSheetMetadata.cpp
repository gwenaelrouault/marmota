#include "SpriteSheetMetadata.h"

#include <fstream>
#include <regex>
#include "nlohmann/json.hpp"

SpriteSheetMetadata::SpriteSheetMetadata(int width, int height) : _width(width), _height(height) {
}

SpriteSheetMetadata::~SpriteSheetMetadata() = default;

void SpriteSheetMetadata::add_tag(const string &name, int from_index, int to_index, bool repeated_frame) {
    _tags.insert({name, AseTag(name, from_index, to_index, repeated_frame)});
}

void SpriteSheetMetadata::add_frame(const string &name, int x, int y, int width, int height, int duration) {
    vector<AseFrame>::iterator where_insert = _frames.end();
    bool found = false;
    int index = 0;
    int to_insert_index = extract_number_from_name(name);
    for (auto it = _frames.begin(); it != _frames.end() && !found; ++it) {
        if (index++ >= to_insert_index) {
            where_insert = it;
            found = true;
        }
    }
    _frames.insert(where_insert, AseFrame(name, x, y, width, height, duration));
}

void SpriteSheetMetadata::add_slice(const string &name, int x, int y, int width, int height) {
    _slices.emplace_back(name, x, y, width, height);
}

int SpriteSheetMetadata::extract_number_from_name(const string &name) {
    regex exp(R"((\d+)\.ase$)");
    smatch match;
    if (regex_search(name, match, exp)) {
        return stoi(match[1]);
    }
    return 0;
}

unique_ptr<SpriteSheetMetadata> SpriteSheetMetadata::parse(const fs::path &path) {
    std::ifstream json_file(path);
    auto parsed_json = nlohmann::json::parse(json_file);
    auto json_meta = parsed_json.at("meta");
    int sp_width = json_meta.at("size").at("w");
    int sp_height = json_meta.at("size").at("h");
    auto result = make_unique<SpriteSheetMetadata>(sp_width, sp_height);
    auto json_frames = parsed_json.at("frames");
    for (auto it = json_frames.items().begin(); it != json_frames.items().end(); ++it) {
        const string &key = it.key();
        auto &value = it.value();
        int x = value.at("frame").at("x");
        int y = value.at("frame").at("y");
        int w = value.at("frame").at("w");
        int h = value.at("frame").at("h");
        int d = value.at("duration");
        result->add_frame(key, x, y, w, h, d);
    }
    nlohmann::json json_tags = json_meta.at("frameTags");
    for (auto &tag: json_tags) {
        string name = tag.at("name");
        int from_index = tag.at("from");
        int to_index = tag.at("to");
        bool is_repeated = !tag.contains("repeat");
        result->add_tag(name, from_index, to_index, is_repeated);
    }
    nlohmann::json json_slices = json_meta.at("slices");
    for (auto &slices: json_slices) {
        string name = slices.at("name");
        nlohmann::json slice_keys = slices.at("keys");
        for (auto &slice_key: slice_keys) {
            nlohmann::json slice_bounds = slice_key.at("bounds");
            int x = slice_bounds.at("x");
            int y = slice_bounds.at("y");
            int w = slice_bounds.at("w");
            int h = slice_bounds.at("h");
            result->add_slice(name, x, y, w, h);
        }
    }
    return std::move(result);
}
