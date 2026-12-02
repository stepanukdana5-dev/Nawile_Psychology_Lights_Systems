# Photo Session Booking System

Training practice, specialty F2 "Software Engineering", variant 18.
Console application in C++17 (OOP, data structures, algorithms).

## Process stages

```
Created -> Prepaid -> Shot -> Selected -> Processed -> Delivered
   |          |
   +----------+--> Cancelled
```

1. Booking a date and a photographer, with a photographer availability check.
2. Prepayment (at least 30% of the price).
3. Photo shoot.
4. Selection of the best photos by rating and processing them through a queue.
5. Final payment and delivery of the materials.

Stages go strictly in order and cannot be skipped. A booking can be cancelled only before the photo shoot,
and cancelling frees the photographer's time.

## The process stops when

- the photographer is already busy at the chosen time;
- the date, time or duration is invalid;
- the prepayment is smaller than 30% or larger than the price;
- a stage is called out of order (for example, a photo shoot without prepayment);
- the final payment is not equal to the remaining amount;
- someone tries to cancel a booking after the photo shoot.

## Project structure

| File | Contents |
|---|---|
| `src/Person.h` | `Person` base class, `Client` and `Photographer` derived classes |
| `src/Photo.h` | `Photo` class: file name, rating, selection and processing flags |
| `src/Booking.h` | `Booking` class: statuses, payments, photos, processing queue |
| `src/Studio.h` | `Studio` class: photographers, clients, bookings, schedule, history, report |
| `src/main.cpp` | Console menu and demo scenario |

## Data structures and algorithms

- `std::vector` - photographers, clients, bookings, photos
- `std::map` + `std::set` - schedule of busy hours for each photographer
- `std::queue` - photos waiting for processing (FIFO)
- `std::stack` - action history, latest action first (LIFO)
- `std::sort`, `std::stable_sort` - sorting photographers, bookings and photos
- `std::find_if` and linear search - finding clients, photographers and bookings

## Build and run

```
g++ -std=c++17 -Wall -o photoshoot src/main.cpp
./photoshoot
```

or with CMake:

```
cmake -S . -B build
cmake --build build
```

Menu item 19 runs a demo scenario that goes through the whole process automatically,
including the attempts that must be blocked.

## Progress

- [x] Day 1: project structure, menu, `Person` / `Client` / `Photographer` classes
- [x] Day 2: booking and photographer availability check
- [x] Day 3: prepayment and photo shoot
- [x] Day 4: selection, processing, delivery, cancellation
- [x] Day 5: search, sorting, action history, saving to file
- [x] Day 6: demo scenario, final README
