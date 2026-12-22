#ifndef MARMOTA_ASSETS_BUILDER_SPRITESHEETMETADATA_H
#define MARMOTA_ASSETS_BUILDER_SPRITESHEETMETADATA_H

#include <exception>
#include <string>
#include <vector>
#include <map>
#include <filesystem>

using namespace std;
namespace fs = std::filesystem;


class AseParseException : public exception {
public:
    AseParseException(const string &msg) : message(msg) {
    }

    const char *what() const noexcept override {
        return message.c_str();
    }

private:
    string message;
};

class AseSlice
{
public:
    AseSlice(const string &name, int x, int y, int w, int h)
        : _name(name), _x(x), _y(y), _width(w), _height(h) {}
    ~AseSlice() {}

    int get_x() const { return _x; }
    int get_y() const { return _y; }
    int get_width() const { return _width; }
    int get_height() const { return _height; }
    const string &get_name() const { return _name; }

private:
    string _name;
    int _x;
    int _y;
    int _width;
    int _height;
};

class AseFrame
{
public:
    AseFrame(const string &name, int x, int y, int w, int h, int duration)
        : _name(name), _x(x), _y(y), _width(w), _height(h), _duration(duration) {}
    ~AseFrame() {}

    const string &get_name() { return _name; }
    int get_x() { return _x; }
    int get_y() { return _y; }
    int get_width() { return _width; }
    int get_height() { return _height; }
    int get_duration() { return _duration; }

    friend ostream &operator<<(std::ostream &os, const AseFrame &f);

private:
    string _name;
    int _x;
    int _y;
    int _width;
    int _height;
    int _duration;
};

class AseTag
{
public:
    AseTag(const string &name, int from_index, int to_index, bool repeated_frame)
        : _name(name), _from(from_index), _to(to_index), _repeated(repeated_frame) {}
    ~AseTag() {}

    const string &get_name() { return _name; }
    int get_from() { return _from; }
    int get_to() { return _to; }
    bool is_repeated() { return _repeated; }

    friend ostream &operator<<(std::ostream &os, const AseTag &p);

private:
    string _name;
    int _from;
    int _to;
    bool _repeated;
};

class SpriteSheetMetadata {
public:
    SpriteSheetMetadata(int width, int height);
    ~SpriteSheetMetadata();

    const map<string, AseTag> &get_tags() { return _tags; }
    const vector<AseFrame> &get_frames() { return _frames; }
    const vector<AseSlice> &get_slices() { return _slices; }

    void add_tag(const string &name, int from_index, int to_index, bool repeated_frame);
    void add_frame(const string &name, int x, int y, int width, int height, int duration);
    void add_slice(const string &name, int x, int y, int width, int height);

    static unique_ptr<SpriteSheetMetadata> parse(const fs::path &path);

private:
    int _width;
    int _height;
    map<string, AseTag> _tags;
    vector<AseFrame> _frames;
    vector<AseSlice> _slices;

    static int extract_number_from_name(const string &name);
};


#endif //MARMOTA_ASSETS_BUILDER_SPRITESHEETMETADATA_H
