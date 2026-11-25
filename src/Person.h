#pragma once
#include <iostream>
#include <string>
#include <utility>

class Person {
public:
    Person(int id, std::string name, std::string phone)
        : id_(id), name_(std::move(name)), phone_(std::move(phone)) {}
    virtual ~Person() = default;

    int id() const { return id_; }
    const std::string& name() const { return name_; }
    const std::string& phone() const { return phone_; }

    virtual std::string role() const = 0;

    virtual void print() const {
        std::cout << "[" << id_ << "] " << role() << ": " << name_ << ", phone " << phone_;
    }

protected:
    int id_;
    std::string name_;
    std::string phone_;
};

class Client : public Person {
public:
    using Person::Person;
    std::string role() const override { return "Client"; }
};

class Photographer : public Person {
public:
    Photographer(int id, std::string name, std::string phone, std::string style, double pricePerHour)
        : Person(id, std::move(name), std::move(phone)),
          style_(std::move(style)), pricePerHour_(pricePerHour) {}

    const std::string& style() const { return style_; }
    double pricePerHour() const { return pricePerHour_; }

    std::string role() const override { return "Photographer"; }

    void print() const override {
        Person::print();
        std::cout << ", style: " << style_ << ", " << pricePerHour_ << " UAH/hour";
    }

private:
    std::string style_;
    double pricePerHour_;
};
