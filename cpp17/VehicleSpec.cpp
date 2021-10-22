#include "VehicleSpec.hpp"

#include <type_traits>
#include <utility>

namespace cpp17 {

void VehicleSpec::set_attribute(SpecAttribute value) {
    attribute_.emplace(std::move(value));
}

void VehicleSpec::clear_attribute() {
    attribute_.reset();
}

std::optional<int> VehicleSpec::as_int() const {
    if (!attribute_.has_value()) {
        return std::nullopt;
    }
    if (const auto* integer = std::get_if<int>(&*attribute_)) {
        return *integer;
    }
    return std::nullopt;
}

std::string VehicleSpec::format_attribute() const {
    if (!attribute_.has_value()) {
        return "unset";
    }
    return std::visit([](const auto& item) -> std::string {
        if constexpr (std::is_same_v<std::decay_t<decltype(item)>, std::string>) {
            return item;
        } else {
            return std::to_string(item);
        }
    }, *attribute_);
}

} // namespace cpp17
