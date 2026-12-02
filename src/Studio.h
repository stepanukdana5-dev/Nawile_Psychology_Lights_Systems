#pragma once
#include <algorithm>
#include <cctype>
#include <fstream>
#include <map>
#include <set>
#include <stack>
#include <stdexcept>
#include <utility>
#include <vector>
#include "Booking.h"
#include "Person.h"

class Studio {
public:
    static constexpr int OPEN_HOUR = 9;
    static constexpr int CLOSE_HOUR = 21;
    static constexpr int MAX_HOURS = 4;

    Studio() {
        photographers_.emplace_back(1, "Olena Koval", "+380501112233", "portrait", 800);
        photographers_.emplace_back(2, "Andrii Melnyk", "+380672223344", "wedding", 1500);
        photographers_.emplace_back(3, "Iryna Shevchenko", "+380933334455", "kids", 650);
        photographers_.emplace_back(4, "Maksym Bondar", "+380994445566", "product", 1000);
    }

    const std::vector<Photographer>& photographers() const { return photographers_; }
    const std::vector<Client>& clients() const { return clients_; }
    const std::vector<Booking>& bookings() const { return bookings_; }

    std::vector<Photographer> photographersByPrice() const {
        std::vector<Photographer> sorted = photographers_;
        std::sort(sorted.begin(), sorted.end(), [](const Photographer& a, const Photographer& b) {
            return a.pricePerHour() < b.pricePerHour();
        });
        return sorted;
    }

    int addClient(const std::string& name, const std::string& phone) {
        int id = nextClientId_++;
        clients_.emplace_back(id, name, phone);
        return id;
    }

    const Client* findClient(int id) const {
        auto it = std::find_if(clients_.begin(), clients_.end(),
                               [id](const Client& c) { return c.id() == id; });
        return it == clients_.end() ? nullptr : &*it;
    }

    const Photographer* findPhotographer(int id) const {
        auto it = std::find_if(photographers_.begin(), photographers_.end(),
                               [id](const Photographer& p) { return p.id() == id; });
        return it == photographers_.end() ? nullptr : &*it;
    }

    Booking* findBooking(int id) {
        auto it = std::find_if(bookings_.begin(), bookings_.end(),
                               [id](const Booking& b) { return b.id() == id; });
        return it == bookings_.end() ? nullptr : &*it;
    }

    bool isAvailable(int photographerId, const std::string& date, int startHour, int hours) const {
        auto it = busy_.find(photographerId);
        if (it == busy_.end()) return true;
        for (int h = startHour; h < startHour + hours; ++h) {
            if (it->second.count({date, h})) return false;
        }
        return true;
    }

    std::vector<int> freeHours(int photographerId, const std::string& date) const {
        std::vector<int> result;
        for (int h = OPEN_HOUR; h < CLOSE_HOUR; ++h) {
            if (isAvailable(photographerId, date, h, 1)) result.push_back(h);
        }
        return result;
    }

    const Booking& createBooking(int clientId, int photographerId, const std::string& date, int startHour, int hours) {
        if (!findClient(clientId)) throw std::invalid_argument("client not found");
        const Photographer* photographer = findPhotographer(photographerId);
        if (!photographer) throw std::invalid_argument("photographer not found");
        if (!isValidDate(date)) throw std::invalid_argument("invalid date, use format YYYY-MM-DD");
        if (hours < 1 || hours > MAX_HOURS)
            throw std::invalid_argument("duration must be from 1 to " + std::to_string(MAX_HOURS) + " hours");
        if (startHour < OPEN_HOUR || startHour + hours > CLOSE_HOUR)
            throw std::invalid_argument("studio works from " + std::to_string(OPEN_HOUR) + ":00 to " +
                                        std::to_string(CLOSE_HOUR) + ":00");
        if (!isAvailable(photographerId, date, startHour, hours))
            throw std::runtime_error("photographer is busy at this time");

        for (int h = startHour; h < startHour + hours; ++h) busy_[photographerId].insert({date, h});
        bookings_.emplace_back(nextBookingId_++, clientId, photographerId, date, startHour, hours,
                               photographer->pricePerHour() * hours);
        return bookings_.back();
    }

    void cancelBooking(int bookingId) {
        Booking* booking = findBooking(bookingId);
        if (!booking) throw std::invalid_argument("booking not found");
        booking->cancel();
        for (int h = booking->startHour(); h < booking->startHour() + booking->hours(); ++h)
            busy_[booking->photographerId()].erase({booking->date(), h});
    }

    void log(const std::string& action) { history_.push(action); }
    const std::stack<std::string>& history() const { return history_; }

    std::vector<const Booking*> searchByClientName(const std::string& query) const {
        std::vector<const Booking*> result;
        std::string needle = toLower(query);
        for (const auto& b : bookings_) {
            const Client* client = findClient(b.clientId());
            if (client && toLower(client->name()).find(needle) != std::string::npos) result.push_back(&b);
        }
        return result;
    }

    std::vector<const Booking*> bookingsOnDate(const std::string& date) const {
        std::vector<const Booking*> result;
        for (const auto& b : bookings_) {
            if (b.date() == date) result.push_back(&b);
        }
        return result;
    }

    std::vector<const Booking*> bookingsWithStatus(BookingStatus status) const {
        std::vector<const Booking*> result;
        for (const auto& b : bookings_) {
            if (b.status() == status) result.push_back(&b);
        }
        return result;
    }

    std::vector<const Booking*> bookingsByDate() const {
        std::vector<const Booking*> result = allBookings();
        std::sort(result.begin(), result.end(), [](const Booking* a, const Booking* b) {
            return std::make_pair(a->date(), a->startHour()) < std::make_pair(b->date(), b->startHour());
        });
        return result;
    }

    std::vector<const Booking*> bookingsByPrice() const {
        std::vector<const Booking*> result = allBookings();
        std::sort(result.begin(), result.end(),
                  [](const Booking* a, const Booking* b) { return a->price() > b->price(); });
        return result;
    }

    void saveReport(const std::string& fileName) const {
        std::ofstream out(fileName);
        if (!out) throw std::runtime_error("cannot open file " + fileName);
        out << "PHOTO STUDIO REPORT\n\nClients (" << clients_.size() << "):\n";
        for (const auto& c : clients_) out << "[" << c.id() << "] " << c.name() << ", phone " << c.phone() << "\n";
        double income = 0;
        out << "\nBookings (" << bookings_.size() << "):\n";
        for (const auto* b : bookingsByDate()) {
            b->print(out);
            out << "\n";
            income += b->paid();
        }
        out << "\nTotal received: " << money(income) << " UAH\n\nHistory (latest first):\n";
        std::stack<std::string> copy = history_;
        while (!copy.empty()) {
            out << "- " << copy.top() << "\n";
            copy.pop();
        }
        if (!out) throw std::runtime_error("failed to write file " + fileName);
    }

private:
    std::vector<const Booking*> allBookings() const {
        std::vector<const Booking*> result;
        for (const auto& b : bookings_) result.push_back(&b);
        return result;
    }

    static std::string toLower(std::string text) {
        for (char& ch : text) ch = static_cast<char>(std::tolower(static_cast<unsigned char>(ch)));
        return text;
    }

    static bool isValidDate(const std::string& date) {
        if (date.size() != 10 || date[4] != '-' || date[7] != '-') return false;
        for (int i : {0, 1, 2, 3, 5, 6, 8, 9}) {
            if (!std::isdigit(static_cast<unsigned char>(date[i]))) return false;
        }
        int year = std::stoi(date.substr(0, 4));
        int month = std::stoi(date.substr(5, 2));
        int day = std::stoi(date.substr(8, 2));
        if (month < 1 || month > 12 || day < 1) return false;
        int daysInMonth[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
        bool leap = (year % 4 == 0 && year % 100 != 0) || year % 400 == 0;
        int maxDay = (month == 2 && leap) ? 29 : daysInMonth[month - 1];
        return day <= maxDay;
    }

    std::vector<Photographer> photographers_;
    std::vector<Client> clients_;
    std::vector<Booking> bookings_;
    std::map<int, std::set<std::pair<std::string, int>>> busy_;
    std::stack<std::string> history_;
    int nextClientId_ = 1;
    int nextBookingId_ = 1;
};
