#include "value.hpp"

namespace cjson {
    int Value::as_int() const {
        if (auto* v = std::get_if<double>(&data_)) {
            double d = *v;

            if (d >= static_cast<double>(INT_MAX)) return INT_MAX;
            if (d <= static_cast<double>(INT_MIN)) return INT_MIN;

            return static_cast<int>(d);
        }

        if (auto* b = std::get_if<bool>(&data_)) {
            return *b ? 1 : 0;
        }

        throw std::runtime_error("Type mismatch: expected number or boolean for as_int()");
    }


    double Value::as_double() const {
        if (auto* v = std::get_if<double>(&data_)) {
            return *v;
        }

        throw std::runtime_error("Type mismatch: expected number for as_double()");
    }
}