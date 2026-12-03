#include "zoo.h"

#include <iostream>
#include <stdexcept>
#include <utility>

void Animal::start_feeding() { feeding_.start(); }
void Animal::finish_feeding() { feeding_.finish(); }
State Animal::feeding_state() const { return feeding_.state(); }

Lion::Lion(double ration_kg) : ration_kg_(ration_kg) {}

std::string Lion::sound() const { return "Roar"; }
double Lion::daily_food_kg() const { return ration_kg_; }

Parrot::Parrot(double ration_kg) : ration_kg_(ration_kg) {}

std::string Parrot::sound() const { return "Squawk"; }
double Parrot::daily_food_kg() const { return ration_kg_; }

Snake::Snake(double ration_kg) : ration_kg_(ration_kg) {}

std::string Snake::sound() const { return "Hiss"; }
double Snake::daily_food_kg() const { return ration_kg_; }

Penguin::Penguin(double ration_kg) : ration_kg_(ration_kg) {}

std::string Penguin::sound() const { return "Honk"; }
double Penguin::daily_food_kg() const { return ration_kg_; }

Elephant::Elephant(double ration_kg) : ration_kg_(ration_kg) {}

std::string Elephant::sound() const { return "Trumpet"; }
double Elephant::daily_food_kg() const { return ration_kg_; }

void Enclosure::add(std::unique_ptr<Animal> animal) {
    if (!animal) throw std::invalid_argument("Missing animal");
    animals_.push_back(std::move(animal));
}

const std::vector<std::unique_ptr<Animal>>& Enclosure::animals() const {
    return animals_;
}

State Feeding::state() const { return state_; }

void Feeding::start() {
    if (state_ != State::Hungry)
        throw std::logic_error("Feeding can start only when hungry");
    state_ = State::Eating;
}

void Feeding::finish() {
    if (state_ != State::Eating)
        throw std::logic_error("Feeding can finish only while eating");
    state_ = State::Full;
}

const char* state_name(State state) {
    switch (state) {
        case State::Hungry: return "Hungry";
        case State::Eating: return "Eating";
        case State::Full: return "Full";
    }
    throw std::logic_error("Unknown state");
}

int main() {
    Enclosure enclosure;
    enclosure.add(std::make_unique<Lion>(5));
    enclosure.add(std::make_unique<Parrot>(0.05));
    enclosure.add(std::make_unique<Snake>(0.1));
    enclosure.add(std::make_unique<Penguin>(1));
    enclosure.add(std::make_unique<Elephant>(100));

    double total = 0;
    for (const auto& animal : enclosure.animals()) {
        const double food = animal->daily_food_kg();
        std::cout << animal->sound() << ", " << food << " kg/day\n";
        total += food;
    }
    std::cout << "Total: " << total << " kg/day\n";

    Animal& lion = *enclosure.animals().at(0);
    const Animal& parrot = *enclosure.animals().at(1);
    std::cout << "Lion: " << state_name(lion.feeding_state());
    lion.start_feeding();
    std::cout << " -> " << state_name(lion.feeding_state());
    lion.finish_feeding();
    std::cout << " -> " << state_name(lion.feeding_state()) << '\n';

    std::cout << "Parrot: " << state_name(parrot.feeding_state()) << '\n';

    try {
        lion.start_feeding();
    } catch (const std::logic_error& error) {
        std::cout << "Invalid transition: " << error.what() << '\n';
    }
}


