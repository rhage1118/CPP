#ifndef Vehicle_hpp
#define Vehicle_hpp

#include "Wheel.hpp"

namespace cpp11 {

typedef enum Colour {
    None = 0,
    Red,
    Yellow,
    Green
} Colour_t;

class Vehicle {
public:
    explicit Vehicle();
    explicit Vehicle(const char *const maker, const Colour_t color=None);
    
    // Rule of Three
    virtual ~Vehicle();
    Vehicle(const Vehicle& other);
    Vehicle& operator=(const Vehicle& other);
    // Rule of Five
    Vehicle(Vehicle&& other);
    Vehicle& operator=(Vehicle&& other);
    
    virtual int move() const;
    
private:
    char*       maker;
    Colour_t    colour;
    Wheel       wheel[4];
};

}

#endif /* Vehicle_hpp */
