#pragma once
#include <iomanip>
#include <sstream>
#include <string>

class Photo {
public:
    explicit Photo(int id) : id_(id) {
        std::ostringstream name;
        name << "IMG_" << std::setw(4) << std::setfill('0') << id << ".jpg";
        fileName_ = name.str();
    }

    int id() const { return id_; }
    const std::string& fileName() const { return fileName_; }

private:
    int id_;
    std::string fileName_;
};
