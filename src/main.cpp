#include <cstdlib>
#include <functional>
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
    studio.log("Client " + name + " added with id " + std::to_string(id));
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

void showFreeHours(const Studio& studio) {
    int photographerId = readInt("Photographer id: ");
    if (!studio.findPhotographer(photographerId)) {
        std::cout << "Photographer not found.\n";
        return;
    }
    std::string date = readLine("Date (YYYY-MM-DD): ");
    std::vector<int> hours = studio.freeHours(photographerId, date);
    if (hours.empty()) {
        std::cout << "No free hours on this date.\n";
        return;
    }
    std::cout << "Free hours:";
    for (int h : hours) std::cout << " " << h << ":00";
    std::cout << "\n";
}

void createBooking(Studio& studio) {
    if (studio.clients().empty()) {
        std::cout << "Add a client first.\n";
        return;
    }
    int clientId = readInt("Client id: ");
    int photographerId = readInt("Photographer id: ");
    std::string date = readLine("Date (YYYY-MM-DD): ");
    int startHour = readInt("Start hour (" + std::to_string(Studio::OPEN_HOUR) + "-" +
                            std::to_string(Studio::CLOSE_HOUR - 1) + "): ");
    int hours = readInt("Duration in hours (1-" + std::to_string(Studio::MAX_HOURS) + "): ");
    try {
        const Booking& booking = studio.createBooking(clientId, photographerId, date, startHour, hours);
        std::cout << "Booking created: ";
        booking.print();
        std::cout << "\n";
        studio.log("Booking " + std::to_string(booking.id()) + " created for " + date);
    } catch (const std::exception& e) {
        std::cout << "Booking failed: " << e.what() << "\n";
    }
}

void listBookings(const Studio& studio) {
    if (studio.bookings().empty()) {
        std::cout << "No bookings yet.\n";
        return;
    }
    for (const auto& b : studio.bookings()) {
        b.print();
        std::cout << "\n";
    }
}

Booking* chooseBooking(Studio& studio) {
    Booking* booking = studio.findBooking(readInt("Booking id: "));
    if (!booking) std::cout << "Booking not found.\n";
    return booking;
}

double readMoney(const std::string& prompt) {
    double value;
    while (true) {
        std::cout << prompt;
        if (std::cin >> value) {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return value;
        }
        if (std::cin.eof()) std::exit(0);
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Error: please enter an amount.\n";
    }
}

void makePrepayment(Studio& studio) {
    Booking* booking = chooseBooking(studio);
    if (!booking) return;
    std::cout << "Full price: " << money(booking->price()) << " UAH, minimum prepayment: "
              << money(booking->minPrepayment()) << " UAH\n";
    double amount = readMoney("Amount: ");
    try {
        booking->prepay(amount);
        studio.log("Booking " + std::to_string(booking->id()) + ": prepayment " + money(amount) + " UAH");
        std::cout << "Prepayment accepted. Status: " << statusName(booking->status()) << "\n";
    } catch (const std::exception& e) {
        std::cout << "Prepayment failed: " << e.what() << "\n";
    }
}

void conductShoot(Studio& studio) {
    Booking* booking = chooseBooking(studio);
    if (!booking) return;
    int count = readInt("Number of photos taken: ");
    try {
        booking->conductShoot(count);
        studio.log("Booking " + std::to_string(booking->id()) + ": photo shoot, " + std::to_string(count) + " photos");
        std::cout << "Photo shoot done, " << booking->photos().size() << " photos saved. Status: "
                  << statusName(booking->status()) << "\n";
    } catch (const std::exception& e) {
        std::cout << "Photo shoot failed: " << e.what() << "\n";
    }
}

void showBookingDetails(Studio& studio) {
    Booking* booking = chooseBooking(studio);
    if (!booking) return;
    booking->print();
    std::cout << "\n";
    const Client* client = studio.findClient(booking->clientId());
    const Photographer* photographer = studio.findPhotographer(booking->photographerId());
    if (client) std::cout << "Client: " << client->name() << ", phone " << client->phone() << "\n";
    if (photographer) std::cout << "Photographer: " << photographer->name() << "\n";
    if (booking->photos().empty()) {
        std::cout << "No photos yet.\n";
        return;
    }
    std::cout << "Photos sorted by rating (" << booking->photos().size() << "):\n";
    for (const auto& photo : booking->photosByRating()) std::cout << "  " << photo.info() << "\n";
    if (booking->photosInQueue() > 0)
        std::cout << "Waiting for processing: " << booking->photosInQueue() << "\n";
}

void selectPhotos(Studio& studio) {
    Booking* booking = chooseBooking(studio);
    if (!booking) return;
    int count = readInt("How many best photos to select: ");
    try {
        booking->selectPhotos(count);
        studio.log("Booking " + std::to_string(booking->id()) + ": " + std::to_string(count) + " photos selected");
        std::cout << count << " photos with the highest rating selected and added to the processing queue.\n";
    } catch (const std::exception& e) {
        std::cout << "Selection failed: " << e.what() << "\n";
    }
}

void processPhotos(Studio& studio) {
    Booking* booking = chooseBooking(studio);
    if (!booking) return;
    if (booking->status() == BookingStatus::Selected)
        std::cout << "Photos in queue: " << booking->photosInQueue() << "\n";
    int count = readInt("How many photos to process now: ");
    try {
        int done = booking->processPhotos(count);
        studio.log("Booking " + std::to_string(booking->id()) + ": " + std::to_string(done) + " photos processed");
        std::cout << done << " photos processed, " << booking->photosInQueue() << " left. Status: "
                  << statusName(booking->status()) << "\n";
    } catch (const std::exception& e) {
        std::cout << "Processing failed: " << e.what() << "\n";
    }
}

void deliverMaterials(Studio& studio) {
    Booking* booking = chooseBooking(studio);
    if (!booking) return;
    std::cout << "Remaining payment: " << money(booking->remainingPayment()) << " UAH\n";
    double amount = readMoney("Amount: ");
    try {
        booking->deliver(amount);
        studio.log("Booking " + std::to_string(booking->id()) + ": final payment " + money(amount) + " UAH, delivered");
        int selected = 0;
        for (const auto& photo : booking->photos()) selected += photo.selected();
        std::cout << "Payment complete. " << selected << " processed photos delivered to the client. Status: "
                  << statusName(booking->status()) << "\n";
    } catch (const std::exception& e) {
        std::cout << "Delivery failed: " << e.what() << "\n";
    }
}

void cancelBooking(Studio& studio) {
    int id = readInt("Booking id: ");
    try {
        studio.cancelBooking(id);
        studio.log("Booking " + std::to_string(id) + " cancelled");
        std::cout << "Booking cancelled, photographer time is free again. Prepayment is not refunded.\n";
    } catch (const std::exception& e) {
        std::cout << "Cancellation failed: " << e.what() << "\n";
    }
}

void printBookings(const std::vector<const Booking*>& list) {
    if (list.empty()) {
        std::cout << "Nothing found.\n";
        return;
    }
    for (const auto* b : list) {
        b->print();
        std::cout << "\n";
    }
}

void searchBookings(const Studio& studio) {
    std::cout << "1. By client name\n2. By date\n3. By status\n";
    switch (readInt("Search by: ")) {
        case 1: printBookings(studio.searchByClientName(readLine("Client name or part of it: "))); break;
        case 2: printBookings(studio.bookingsOnDate(readLine("Date (YYYY-MM-DD): "))); break;
        case 3: {
            std::cout << "0. Created\n1. Prepaid\n2. Shot\n3. Selected\n4. Processed\n5. Delivered\n6. Cancelled\n";
            int status = readInt("Status: ");
            if (status < 0 || status > 6) {
                std::cout << "No such status.\n";
                return;
            }
            printBookings(studio.bookingsWithStatus(static_cast<BookingStatus>(status)));
            break;
        }
        default: std::cout << "No such option.\n";
    }
}

void sortBookings(const Studio& studio) {
    std::cout << "1. By date and time\n2. By price (highest first)\n";
    switch (readInt("Sort by: ")) {
        case 1: printBookings(studio.bookingsByDate()); break;
        case 2: printBookings(studio.bookingsByPrice()); break;
        default: std::cout << "No such option.\n";
    }
}

void showHistory(const Studio& studio) {
    std::stack<std::string> copy = studio.history();
    if (copy.empty()) {
        std::cout << "History is empty.\n";
        return;
    }
    std::cout << "Latest actions first:\n";
    while (!copy.empty()) {
        std::cout << "- " << copy.top() << "\n";
        copy.pop();
    }
}

void saveReport(const Studio& studio) {
    const std::string fileName = "report.txt";
    try {
        studio.saveReport(fileName);
        std::cout << "Report saved to " << fileName << "\n";
    } catch (const std::exception& e) {
        std::cout << "Saving failed: " << e.what() << "\n";
    }
}

void demoStep(int number, const std::string& title, const std::function<void()>& action) {
    std::cout << "\nStep " << number << ". " << title << "\n";
    try {
        action();
    } catch (const std::exception& e) {
        std::cout << "  Blocked: " << e.what() << "\n";
    }
}

void runDemo() {
    Studio demo;
    const std::string date = "2026-12-20";
    int clientId = demo.addClient("Demo Client", "+380000000000");
    Booking* booking = nullptr;
    std::cout << "\n===== Demo scenario (separate data, your records are not changed) =====\n";

    demoStep(1, "Create booking: photographer 1, " + date + ", 10:00, 2 hours", [&] {
        int id = demo.createBooking(clientId, 1, date, 10, 2).id();
        booking = demo.findBooking(id);
        std::cout << "  ";
        booking->print();
        std::cout << "\n";
    });
    demoStep(2, "Try to book the same photographer at 11:00", [&] {
        demo.createBooking(clientId, 1, date, 11, 1);
    });
    demoStep(3, "Try to start the photo shoot without prepayment", [&] { booking->conductShoot(10); });
    demoStep(4, "Make the minimum prepayment", [&] {
        booking->prepay(booking->minPrepayment());
        std::cout << "  Paid " << money(booking->paid()) << " UAH, status: " << statusName(booking->status()) << "\n";
    });
    demoStep(5, "Conduct the photo shoot: 12 photos", [&] {
        booking->conductShoot(12);
        std::cout << "  Status: " << statusName(booking->status()) << "\n";
    });
    demoStep(6, "Try to cancel after the photo shoot", [&] { demo.cancelBooking(booking->id()); });
    demoStep(7, "Select 5 best photos", [&] {
        booking->selectPhotos(5);
        for (const auto& photo : booking->photosByRating()) std::cout << "  " << photo.info() << "\n";
    });
    demoStep(8, "Try to deliver before processing is finished", [&] {
        booking->deliver(booking->remainingPayment());
    });
    demoStep(9, "Process photos from the queue: 3, then 2", [&] {
        booking->processPhotos(3);
        std::cout << "  Left in queue: " << booking->photosInQueue() << "\n";
        booking->processPhotos(2);
        std::cout << "  Left in queue: " << booking->photosInQueue() << ", status: "
                  << statusName(booking->status()) << "\n";
    });
    demoStep(10, "Final payment and delivery", [&] {
        booking->deliver(booking->remainingPayment());
        std::cout << "  Paid " << money(booking->paid()) << " of " << money(booking->price())
                  << " UAH, status: " << statusName(booking->status()) << "\n";
    });
    demoStep(11, "Create a second booking and cancel it", [&] {
        int id = demo.createBooking(clientId, 2, date, 15, 1).id();
        std::cout << "  Free hours of photographer 2 before cancel: " << demo.freeHours(2, date).size() << "\n";
        demo.cancelBooking(id);
        std::cout << "  Free hours of photographer 2 after cancel: " << demo.freeHours(2, date).size() << "\n";
    });
    std::cout << "\nDemo finished.\n";
}

int main() {
    Studio studio;

    while (true) {
        std::cout << "\n===== Photo Studio =====\n"
                  << "1. List photographers\n"
                  << "2. Photographers by price\n"
                  << "3. Add client\n"
                  << "4. List clients\n"
                  << "5. Photographer free hours\n"
                  << "6. Create booking\n"
                  << "7. List bookings\n"
                  << "8. Make prepayment\n"
                  << "9. Conduct photo shoot\n"
                  << "10. Booking details\n"
                  << "11. Select best photos\n"
                  << "12. Process photos\n"
                  << "13. Final payment and delivery\n"
                  << "14. Cancel booking\n"
                  << "15. Search bookings\n"
                  << "16. Sort bookings\n"
                  << "17. Action history\n"
                  << "18. Save report to file\n"
                  << "19. Run demo scenario\n"
                  << "0. Exit\n";

        switch (readInt("Your choice: ")) {
            case 1: printList(studio.photographers()); break;
            case 2: printList(studio.photographersByPrice()); break;
            case 3: addClient(studio); break;
            case 4: listClients(studio); break;
            case 5: showFreeHours(studio); break;
            case 6: createBooking(studio); break;
            case 7: listBookings(studio); break;
            case 8: makePrepayment(studio); break;
            case 9: conductShoot(studio); break;
            case 10: showBookingDetails(studio); break;
            case 11: selectPhotos(studio); break;
            case 12: processPhotos(studio); break;
            case 13: deliverMaterials(studio); break;
            case 14: cancelBooking(studio); break;
            case 15: searchBookings(studio); break;
            case 16: sortBookings(studio); break;
            case 17: showHistory(studio); break;
            case 18: saveReport(studio); break;
            case 19: runDemo(); break;
            case 0: std::cout << "Goodbye!\n"; return 0;
            default: std::cout << "No such option.\n";
        }
    }
}
