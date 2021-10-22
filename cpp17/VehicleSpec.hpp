#pragma once

#include <optional>
#include <string>
#include <variant>

namespace cpp17 {

using SpecAttribute = std::variant<int, double, std::string>;

class VehicleSpec {
public:
    void set_attribute(SpecAttribute value);
    void clear_attribute();
    std::optional<int> as_int() const;
    std::string format_attribute() const;

private:
    std::optional<SpecAttribute> attribute_;
};

} // namespace cpp17
