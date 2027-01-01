#include <iostream>

#include "VehicleSpec.hpp"

namespace cpp17 {

void main()
{
    std::cout << "---------- cpp17 main ---------- \n";

    VehicleSpec spec;
    std::cout << "Initial: " << spec.format_attribute() << '\n';

    spec.set_attribute(4);
    if (auto doors = spec.as_int()) {
        std::cout << "Doors: " << *doors << '\n';
    }

    spec.set_attribute(35.5);
    std::cout << "Pressure: " << spec.format_attribute() << '\n';

    spec.set_attribute(std::string{"AWD"});
    std::cout << "Drivetrain: " << spec.format_attribute() << '\n';

    spec.clear_attribute();
    std::cout << "Cleared: " << spec.format_attribute() << '\n';

}

}
