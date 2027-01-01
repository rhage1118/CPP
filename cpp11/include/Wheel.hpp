#ifndef Wheel_hpp
#define Wheel_hpp

#include "Tire.hpp"

namespace cpp11 {

class Wheel {
public:
    // Default + Rule of Three
    Wheel();
    Wheel(const Wheel&);
    ~Wheel();
    Wheel& operator=(const Wheel&);
    // Rule of Five
    Wheel(Wheel&&);
    Wheel& operator=(Wheel&&);
    
    void display() const;
private:
    Tire    tire;
};

}

#endif /* Wheel_hpp */
