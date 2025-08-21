//LLAMA2-13B DATASET v1.0 Category: Unit converter ; Style: mathematical
#include <stdio.h>
#include <math.h>

// Define conversion factors
const double c_factor = 12.0 / 5.0;  // conversion factor for Celsius to Fahrenheit
const double f_factor = 5.0 / 12.0;  // conversion factor for Fahrenheit to Celsius
const double kg_factor = 1.0 / 2.2;   // conversion factor for kilograms to pounds
const double lb_factor = 2.2 / 1.0;   // conversion factor for pounds to kilograms
const double m_factor = 1000.0 / 3.2808;  // conversion factor for meters to feet
const double ft_factor = 3.2808 / 1000.0;  // conversion factor for feet to meters

// Define unit types and their abbreviations
enum unit_types {
    UNIT_CELSIUS = 0,
    UNIT_FAHRENHEIT,
    UNIT_KILOGRAMS,
    UNIT_POUNDS,
    UNIT_METERS,
    UNIT_FEET
};

typedef struct {
    int unit_type;  // unit type ( Celsius, Fahrenheit, kilograms, pounds, meters, feet)
    double value;   // value of the unit
} unit_t;

// Function to convert a value from one unit to another
unit_t convert_unit(double value, enum unit_types from_unit, enum unit_types to_unit) {
    switch (from_unit) {
        case UNIT_CELSIUS:
            if (to_unit == UNIT_FAHRENHEIT) {
                return (unit_t) { UNIT_FAHRENHEIT, value * c_factor };
            } else if (to_unit == UNIT_KILOGRAMS) {
                return (unit_t) { UNIT_KILOGRAMS, value * kg_factor };
            } else if (to_unit == UNIT_POUNDS) {
                return (unit_t) { UNIT_POUNDS, value * lb_factor };
            } else if (to_unit == UNIT_METERS) {
                return (unit_t) { UNIT_METERS, value * m_factor };
            } else if (to_unit == UNIT_FEET) {
                return (unit_t) { UNIT_FEET, value * ft_factor };
            }
            break;
        case UNIT_FAHRENHEIT:
            if (to_unit == UNIT_CELSIUS) {
                return (unit_t) { UNIT_CELSIUS, value / c_factor };
            } else if (to_unit == UNIT_KILOGRAMS) {
                return (unit_t) { UNIT_KILOGRAMS, value / kg_factor };
            } else if (to_unit == UNIT_POUNDS) {
                return (unit_t) { UNIT_POUNDS, value / lb_factor };
            } else if (to_unit == UNIT_METERS) {
                return (unit_t) { UNIT_METERS, value / m_factor };
            } else if (to_unit == UNIT_FEET) {
                return (unit_t) { UNIT_FEET, value / ft_factor };
            }
            break;
        case UNIT_KILOGRAMS:
            if (to_unit == UNIT_POUNDS) {
                return (unit_t) { UNIT_POUNDS, value / kg_factor };
            } else if (to_unit == UNIT_FEET) {
                return (unit_t) { UNIT_FEET, value / kg_factor * ft_factor };
            }
            break;
        case UNIT_POUNDS:
            if (to_unit == UNIT_KILOGRAMS) {
                return (unit_t) { UNIT_KILOGRAMS, value / lb_factor };
            } else if (to_unit == UNIT_FEET) {
                return (unit_t) { UNIT_FEET, value / lb_factor * ft_factor };
            }
            break;
        case UNIT_METERS:
            if (to_unit == UNIT_FEET) {
                return (unit_t) { UNIT_FEET, value / m_factor };
            }
            break;
        case UNIT_FEET:
            if (to_unit == UNIT_METERS) {
                return (unit_t) { UNIT_METERS, value / ft_factor };
            }
            break;
        default:
            break;
    }
    return (unit_t) { 0, 0 };  // invalid unit conversion
}

int main() {
    unit_t convert;
    double value;

    // Example usage of the convert_unit function
    value = 20.0;
    convert = convert_unit(value, UNIT_CELSIUS, UNIT_FAHRENHEIT);
    printf("Value in Fahrenheit: %f\n", convert.value);

    value = 50.0;
    convert = convert_unit(value, UNIT_KILOGRAMS, UNIT_POUNDS);
    printf("Value in Pounds: %f\n", convert.value);

    value = 10.0;
    convert = convert_unit(value, UNIT_METERS, UNIT_FEET);
    printf("Value in Feet: %f\n", convert.value);

    return 0;
}