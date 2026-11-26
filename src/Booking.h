#pragma once
#include <iostream>
#include <string>
#include <utility>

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

class Booking {
public:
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
    BookingStatus status() const { return status_; }

    void print() const {
        std::cout << "[" << id_ << "] " << date_ << " " << startHour_ << ":00-" << startHour_ + hours_ << ":00"
                  << ", client " << clientId_ << ", photographer " << photographerId_
                  << ", price " << price_ << " UAH, status: " << statusName(status_);
    }

private:
    int id_;
    int clientId_;
    int photographerId_;
    std::string date_;
    int startHour_;
    int hours_;
    double price_;
    BookingStatus status_ = BookingStatus::Created;
};
