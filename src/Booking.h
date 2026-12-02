#pragma once
#include <algorithm>
#include <cmath>
#include <iostream>
#include <queue>
#include <random>
#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>
#include "Photo.h"

enum class BookingStatus { Created, Prepaid, Shot, Selected, Processed, Delivered, Cancelled };

inline std::string statusName(BookingStatus status) {
    switch (status) {
        case BookingStatus::Created: return "Created";
        case BookingStatus::Prepaid: return "Prepaid";
        case BookingStatus::Shot: return "Shot";
        case BookingStatus::Selected: return "Selected";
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
    double remainingPayment() const { return price_ - paid_; }
    size_t photosInQueue() const { return processingQueue_.size(); }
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
        std::mt19937 rng(id_);
        std::uniform_int_distribution<int> rating(1, 10);
        for (int i = 1; i <= photoCount; ++i) photos_.emplace_back(i, rating(rng));
        status_ = BookingStatus::Shot;
    }

    std::vector<Photo> photosByRating() const {
        std::vector<Photo> sorted = photos_;
        std::stable_sort(sorted.begin(), sorted.end(),
                         [](const Photo& a, const Photo& b) { return a.rating() > b.rating(); });
        return sorted;
    }

    void selectPhotos(int count) {
        requireStatus(BookingStatus::Shot, "select photos");
        if (count < 1 || count > static_cast<int>(photos_.size()))
            throw std::invalid_argument("number of selected photos must be from 1 to " +
                                        std::to_string(photos_.size()));
        std::vector<Photo> best = photosByRating();
        for (int i = 0; i < count; ++i) {
            int index = best[i].id() - 1;
            photos_[index].select();
            processingQueue_.push(index);
        }
        status_ = BookingStatus::Selected;
    }

    int processPhotos(int count) {
        requireStatus(BookingStatus::Selected, "process photos");
        if (count < 1) throw std::invalid_argument("number of photos to process must be at least 1");
        int done = 0;
        while (done < count && !processingQueue_.empty()) {
            photos_[processingQueue_.front()].process();
            processingQueue_.pop();
            ++done;
        }
        if (processingQueue_.empty()) status_ = BookingStatus::Processed;
        return done;
    }

    void deliver(double amount) {
        requireStatus(BookingStatus::Processed, "deliver materials");
        if (std::fabs(amount - remainingPayment()) > 0.01)
            throw std::invalid_argument("final payment must be exactly " + money(remainingPayment()) + " UAH");
        paid_ = price_;
        status_ = BookingStatus::Delivered;
    }

    void cancel() {
        if (status_ != BookingStatus::Created && status_ != BookingStatus::Prepaid)
            throw std::runtime_error("cannot cancel: booking status is " + statusName(status_) +
                                     ", cancellation is possible only before the photo shoot");
        status_ = BookingStatus::Cancelled;
    }

    void print(std::ostream& out = std::cout) const {
        out << "[" << id_ << "] " << date_ << " " << startHour_ << ":00-" << startHour_ + hours_ << ":00"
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
    std::queue<int> processingQueue_;
};
