#pragma once
#include <algorithm>
#include <vector>
#include "Person.h"

class Studio {
public:
    Studio() {
        photographers_.emplace_back(1, "Olena Koval", "+380501112233", "portrait", 800);
        photographers_.emplace_back(2, "Andrii Melnyk", "+380672223344", "wedding", 1500);
        photographers_.emplace_back(3, "Iryna Shevchenko", "+380933334455", "kids", 650);
        photographers_.emplace_back(4, "Maksym Bondar", "+380994445566", "product", 1000);
    }

    const std::vector<Photographer>& photographers() const { return photographers_; }
    const std::vector<Client>& clients() const { return clients_; }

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

private:
    std::vector<Photographer> photographers_;
    std::vector<Client> clients_;
    int nextClientId_ = 1;
};
