//LLAMA2-13B DATASET v1.0 Category: Unit converter ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define UNIT_CONVERTER_MAX_UNITS 10
#define UNIT_CONVERTER_MAX_CONVERSIONS 10

// Structure to hold a unit and its conversion factors
typedef struct {
    char *name;
    double conversion_factor;
} unit_t;

// Array to store all available units
unit_t units[UNIT_CONVERTER_MAX_UNITS] = {
    {"meter", 1.0},
    {"foot", 0.3048},
    {"inch", 0.0254},
    {"yard", 0.9144},
    {"mile", 1609.344},
    {"kilometer", 1.0},
    {"mile", 1.609344},
    {"foot", 12.0},
    {"inch", 12.0 / 0.0254}
};

// Function to convert a value from one unit to another
double convert_unit(double value, unit_t from_unit, unit_t to_unit) {
    return value * from_unit.conversion_factor / to_unit.conversion_factor;
}

int main() {
    double value = 10.0;
    unit_t from_unit = {"meter", 1.0};
    unit_t to_unit = {"foot", 0.3048};

    // Convert value from meters to feet
    double feet = convert_unit(value, from_unit, to_unit);
    printf("Value in feet: %f\n", feet);

    // Convert value from meters to inches
    double inches = convert_unit(value, from_unit, units[1]);
    printf("Value in inches: %f\n", inches);

    // Convert value from meters to yards
    double yards = convert_unit(value, from_unit, units[2]);
    printf("Value in yards: %f\n", yards);

    // Convert value from meters to miles
    double miles = convert_unit(value, from_unit, units[3]);
    printf("Value in miles: %f\n", miles);

    // Convert value from feet to meters
    double meters = convert_unit(value, to_unit, from_unit);
    printf("Value in meters: %f\n", meters);

    // Convert value from feet to inches
    double inches_2 = convert_unit(value, to_unit, units[1]);
    printf("Value in inches (2): %f\n", inches_2);

    // Convert value from feet to yards
    double yards_2 = convert_unit(value, to_unit, units[2]);
    printf("Value in yards (2): %f\n", yards_2);

    // Convert value from feet to miles
    double miles_2 = convert_unit(value, to_unit, units[3]);
    printf("Value in miles (2): %f\n", miles_2);

    return 0;
}