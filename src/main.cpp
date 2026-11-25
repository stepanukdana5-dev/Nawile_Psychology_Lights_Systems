#include <cstdlib>
#include <iostream>
#include <limits>
#include <string>
#include "Studio.h"

int readInt(const std::string& prompt) {
    int value;
    while (true) {
        std::cout << prompt;
        if (std::cin >> value) {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return value;
        }
        if (std::cin.eof()) std::exit(0);
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Error: please enter a number.\n";
    }
}

std::string readLine(const std::string& prompt) {
    std::string line;
    while (true) {
        std::cout << prompt;
        if (!std::getline(std::cin, line)) std::exit(0);
        if (!line.empty()) return line;
        std::cout << "Error: field cannot be empty.\n";
    }
}

void printList(const std::vector<Photographer>& list) {
    for (const auto& p : list) {
        p.print();
        std::cout << "\n";
    }
}

void addClient(Studio& studio) {
    std::string name = readLine("Client name: ");
    std::string phone = readLine("Phone: ");
    int id = studio.addClient(name, phone);
    std::cout << "Client added, id = " << id << "\n";
}

void listClients(const Studio& studio) {
    if (studio.clients().empty()) {
        std::cout << "No clients yet.\n";
        return;
    }
    for (const auto& c : studio.clients()) {
        c.print();
        std::cout << "\n";
    }
}

int main() {
    Studio studio;

    while (true) {
        std::cout << "\n===== Photo Studio =====\n"
                  << "1. List photographers\n"
                  << "2. Photographers by price\n"
                  << "3. Add client\n"
                  << "4. List clients\n"
                  << "0. Exit\n";

        switch (readInt("Your choice: ")) {
            case 1: printList(studio.photographers()); break;
            case 2: printList(studio.photographersByPrice()); break;
            case 3: addClient(studio); break;
            case 4: listClients(studio); break;
            case 0: std::cout << "Goodbye!\n"; return 0;
            default: std::cout << "No such option.\n";
        }
    }
}
