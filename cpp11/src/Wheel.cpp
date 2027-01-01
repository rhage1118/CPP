#include <iostream>
#include <utility>

#include "Wheel.hpp"

namespace cpp11 {

Wheel::Wheel()
{
    std::cout << "Wheel: default constructor\n";
}

Wheel::Wheel(const Wheel& other)
: tire(other.tire)
{
    std::cout << "Wheel: copy constructor\n";
}

Wheel::~Wheel()
{
    std::cout << "Wheel destructor\n";
}

Wheel& Wheel::operator=(const Wheel& other)
{
    std::cout << "Wheel copy assignment\n";
    if (this != &other)
    {
        tire = other.tire;
    }
    
    return *this;
}

Wheel::Wheel(Wheel&& other)
: tire(std::move(other.tire))
{
    std::cout << "Wheel move constructor\n";
}

Wheel& Wheel::operator=(Wheel&& other)
{
    std::cout << "Wheel move assignment\n";
    
    if (this != &other)
    {
        tire = std::move(other.tire);
    }
    
    return *this;
}


void Wheel::display() const
{
    std::cout << "Wheel::display\n";
}

}
