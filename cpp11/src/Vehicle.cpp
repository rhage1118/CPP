#include <iostream>
#include <initializer_list>
#include <string.h>
#include "Vehicle.hpp"

namespace cpp11 {

Vehicle::Vehicle()
    : maker(nullptr)
    , colour(None)
{
    std::cout << "Vehicle: default constructor\n";
}

Vehicle::Vehicle(const char *const maker, const Colour_t colour)
    : colour(colour)
{
    std::cout << "Vehicle: complex constructor\n";
    if (maker == NULL) {
        this->maker = nullptr;
    } else {
        size_t const len = strlen(maker);
        this->maker = new char[len + 1];
        snprintf(this->maker, len+1, "%s", maker);
    }
}

Vehicle::~Vehicle()
{
    std::cout << "Vehicle: destructor\n";
    
    delete [] maker;
    maker = nullptr;
}

Vehicle::Vehicle(const Vehicle& other)
    : Vehicle(other.maker, other.colour)
{
    std::cout << "copy constructor\n";
}

Vehicle& Vehicle::operator=(const Vehicle& other)
{
    std::cout << "Vehicle: copy assignment\n";
    if (this != &other) {
        delete [] maker;
        
        if (other.maker != nullptr) {
            size_t const len = strlen(other.maker);
            maker = new char[len + 1];
            snprintf(maker, len+1, "%s", other.maker);
        } else {
            maker = nullptr;
        }
        colour = other.colour;
        
        for(int i=0; i<4; i++) {
            wheel[i] = other.wheel[i];
        }
    }
    return *this;
}

Vehicle::Vehicle(Vehicle&& other)
    : maker( std::move(other.maker) )
    , colour( std::move(other.colour) )
{
    std::cout << "Vehicle: move constructor\n";
    
    for(int i=0; i<4; i++) {
        wheel[i] = std::move(other.wheel[i]);
    }
    
    other.maker = nullptr;
    other.colour = None;
}

Vehicle& Vehicle::operator=(Vehicle&& other)
{
    std::cout << "Vehicle: move assignment\n";
    
    // clear my own resoources
    delete [] maker;
    
    // steal other resource
    maker = std::move(other.maker);
    colour = std::move(other.colour);
    for(int i=0; i<4; i++) {
        wheel[i] = std::move(other.wheel[i]);
    }
    
    // empty other resource
    other.maker = nullptr;
    other.colour = None;
    
    return *this;
}

int Vehicle::move() const
{
    std::cout << "Vehicle::move(), maker=" << maker << ", Colour=" << colour << "\n";
    return 0;
}

}
