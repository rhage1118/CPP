#include <iostream>
#include "DerivedVehicle.hpp"

namespace cpp11 {

int DerivedVehicle::move() const
{
    std::cout << "DerivedVehicle::move()\n";
    return 0;
}

}
