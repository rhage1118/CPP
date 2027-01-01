#ifndef DerivedVehicle_hpp
#define DerivedVehicle_hpp

#include "Vehicle.hpp"

namespace cpp11 {

class DerivedVehicle : public Vehicle {
public:
    DerivedVehicle() = default;
    
    // Rule of Three
    ~DerivedVehicle() override = default;
    DerivedVehicle(const DerivedVehicle& other) = default;
    DerivedVehicle& operator=(const DerivedVehicle& other) = default;
    // Rule of Five
    DerivedVehicle(DerivedVehicle&& other) = default;
    DerivedVehicle& operator=(DerivedVehicle&& other) = default;
    
    int move() const override;
};

}

#endif /* DerivedVehicle_hpp */
