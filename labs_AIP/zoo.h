#ifndef ZOO_H
#define ZOO_H

#include <memory>
#include <string>
#include <vector>

enum class State { Hungry, Eating, Full };

class Feeding {
    State state_ = State::Hungry;
public:
    State state() const;
    void start();
    void finish();
};

class Animal {
    Feeding feeding_;
public:
    void start_feeding();
    void finish_feeding();
    State feeding_state() const;
    virtual ~Animal() = default;
    virtual std::string sound() const = 0;
    virtual double daily_food_kg() const = 0;
};

class Lion : public Animal {
    double ration_kg_;
public:
    explicit Lion(double ration_kg);
    std::string sound() const override;
    double daily_food_kg() const override;
};

class Parrot : public Animal {
    double ration_kg_;
public:
    explicit Parrot(double ration_kg);
    std::string sound() const override;
    double daily_food_kg() const override;
};

class Snake : public Animal {
    double ration_kg_;
public:
    explicit Snake(double ration_kg);
    std::string sound() const override;
    double daily_food_kg() const override;
};

class Penguin : public Animal {
    double ration_kg_;
public:
    explicit Penguin(double ration_kg);
    std::string sound() const override;
    double daily_food_kg() const override;
};

class Elephant : public Animal {
    double ration_kg_;
public:
    explicit Elephant(double ration_kg);
    std::string sound() const override;
    double daily_food_kg() const override;
};

class Enclosure {
    std::vector<std::unique_ptr<Animal>> animals_;
public:
    void add(std::unique_ptr<Animal> animal);
    const std::vector<std::unique_ptr<Animal>>& animals() const;
};

#endif


