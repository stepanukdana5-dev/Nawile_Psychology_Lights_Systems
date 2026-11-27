#pragma once
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>
#include "Photo.h"

enum class BookingStatus { Created, Prepaid, Shot, Processed, Delivered, Cancelled };

inline std::string statusName(BookingStatus status) {
    switch (status) {
        case BookingStatus::Created: return "Created";
        case BookingStatus::Prepaid: return "Prepaid";
        case BookingStatus::Shot: return "Shot";
        case BookingStatus::Processed: return "Processed";
        case BookingStatus::Delivered: return "Delivered";
        case BookingStatus::Cancelled: return "Cancelled";
    }
    return "Unknown";
}

inline std::string money(double amount) {
    std::ostringstream out;
    out << amount;
    return out.str();
}

class Booking {
public:
    static constexpr double MIN_PREPAY_PERCENT = 30;
    static constexpr int MAX_PHOTOS = 500;

    Booking(int id, int clientId, int photographerId, std::string date, int startHour, int hours, double price)
        : id_(id), clientId_(clientId), photographerId_(photographerId), date_(std::move(date)),
          startHour_(startHour), hours_(hours), price_(price) {}

    int id() const { return id_; }
    int clientId() const { return clientId_; }
    int photographerId() const { return photographerId_; }
    const std::string& date() const { return date_; }
    int startHour() const { return startHour_; }
    int hours() const { return hours_; }
    double price() const { return price_; }
    double paid() const { return paid_; }
    double minPrepayment() const { return price_ * MIN_PREPAY_PERCENT / 100; }
    BookingStatus status() const { return status_; }
    const std::vector<Photo>& photos() const { return photos_; }

    void prepay(double amount) {
        requireStatus(BookingStatus::Created, "make prepayment");
        if (amount < minPrepayment())
            throw std::invalid_argument("prepayment must be at least " + money(minPrepayment()) + " UAH");
        if (amount > price_) throw std::invalid_argument("prepayment cannot be more than the full price");
        paid_ = amount;
        status_ = BookingStatus::Prepaid;
    }

    void conductShoot(int photoCount) {
        requireStatus(BookingStatus::Prepaid, "conduct photo shoot");
        if (photoCount < 1 || photoCount > MAX_PHOTOS)
            throw std::invalid_argument("number of photos must be from 1 to " + std::to_string(MAX_PHOTOS));
        for (int i = 1; i <= photoCount; ++i) photos_.emplace_back(i);
        status_ = BookingStatus::Shot;
    }

    void print() const {
        std::cout << "[" << id_ << "] " << date_ << " " << startHour_ << ":00-" << startHour_ + hours_ << ":00"
                  << ", client " << clientId_ << ", photographer " << photographerId_
                  << ", price " << price_ << " UAH, paid " << paid_ << " UAH, status: " << statusName(status_);
    }

private:
    void requireStatus(BookingStatus expected, const std::string& action) const {
        if (status_ != expected)
            throw std::runtime_error("cannot " + action + ": booking status is " + statusName(status_) +
                                     ", expected " + statusName(expected));
    }

    int id_;
    int clientId_;
    int photographerId_;
    std::string date_;
    int startHour_;
    int hours_;
    double price_;
    double paid_ = 0;
    BookingStatus status_ = BookingStatus::Created;
    std::vector<Photo> photos_;
};
