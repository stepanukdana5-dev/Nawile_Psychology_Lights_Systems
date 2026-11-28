# Photo Session Booking System

Training practice, specialty F2 "Software Engineering", variant 18.
Console application in C++ (OOP, data structures, algorithms).

## Process stages

1. Booking a date and a photographer (with photographer availability check).
2. Prepayment.
3. Photo shoot.
4. Photo selection and processing.
5. Delivery of the final materials.

Stages go strictly in order and cannot be skipped. A booking can be cancelled.

## Build

```
g++ -std=c++17 -Wall -o photoshoot src/main.cpp
```

or with CMake:

```
cmake -S . -B build
cmake --build build
```

## Progress

- [x] Day 1: project structure, menu, `Person` / `Client` / `Photographer` classes
- [x] Day 2: booking and photographer availability check
- [x] Day 3: prepayment and photo shoot
- [x] Day 4: selection, processing, delivery, cancellation
- [ ] Day 5: search, sorting, action history, saving to file
- [ ] Day 6: demo scenario, bug fixes
