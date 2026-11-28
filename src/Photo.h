#pragma once
#include <iomanip>
#include <sstream>
#include <string>

class Photo {
public:
    Photo(int id, int rating) : id_(id), rating_(rating) {
        std::ostringstream name;
        name << "IMG_" << std::setw(4) << std::setfill('0') << id << ".jpg";
        fileName_ = name.str();
    }

    int id() const { return id_; }
    const std::string& fileName() const { return fileName_; }
    int rating() const { return rating_; }
    bool selected() const { return selected_; }
    bool processed() const { return processed_; }

    void select() { selected_ = true; }
    void process() { processed_ = true; }

    std::string info() const {
        std::string text = fileName_ + " (rating " + std::to_string(rating_);
        if (selected_) text += ", selected";
        if (processed_) text += ", processed";
        return text + ")";
    }

private:
    int id_;
    std::string fileName_;
    int rating_;
    bool selected_ = false;
    bool processed_ = false;
};
