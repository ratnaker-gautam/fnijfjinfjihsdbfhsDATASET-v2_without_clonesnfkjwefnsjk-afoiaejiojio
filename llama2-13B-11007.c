//LLAMA2-13B DATASET v1.0 Category: Unit converter ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define a struct to hold unit information
typedef struct {
    char name[20];  // unit name (e.g. "cm", "m", "km")
    double value;   // unit value (e.g. 100.0, 2.54, 0.001)
} Unit;

// Define an array to store all units
Unit units[10] = {
    {"cm", 10.0},
    {"m", 100.0},
    {"km", 100000.0},
    {"inch", 2.54},
    {"foot", 12.0},
    {"yard", 36.0},
    {"mile", 1609.34},
    {"liter", 1000.0},
    {"gallon", 3785.0}
};

// Function to convert a value from one unit to another
double convert(double value, char from_unit[20], char to_unit[20]) {
    int i = 0;
    for (i = 0; i < sizeof(units) / sizeof(units[0]); i++) {
        if (strcmp(from_unit, units[i].name) == 0) {
            break;
        }
    }
    if (i == sizeof(units) / sizeof(units[0])) {
        printf("Invalid unit %s\n", from_unit);
        return 0;
    }
    double factor = units[i].value / units[i].value;
    return value * factor;
}

int main() {
    double value = 100.0;
    char from_unit[] = "m";
    char to_unit[] = "inch";

    // Convert value from meters to inches
    double inches = convert(value, from_unit, to_unit);
    printf("Value in inches: %f\n", inches);

    // Convert value from meters to kilometers
    double kilometers = convert(value, from_unit, "km");
    printf("Value in kilometers: %f\n", kilometers);

    return 0;
}