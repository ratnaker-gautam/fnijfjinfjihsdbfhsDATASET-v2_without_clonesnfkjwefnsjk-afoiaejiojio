//LLAMA2-13B DATASET v1.0 Category: Unit converter ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

// Structure to hold a single unit of measurement
typedef struct {
    char name[20];  // Name of the unit (e.g. "inch")
    double conversion_factor;  // Conversion factor to convert to other units (e.g. 1 inch = 2.54 cm)
} Unit;

// Array to hold all available units
Unit units[] = {
    {"inch", 2.54},
    {"centimeter", 100},
    {"meter", 100000},
    {"kilometer", 100000000},
    {"pound", 0.453592},
    {"ounce", 0.0283495},
    {"gram", 0.001},
    {"kilogram", 1000},
    {"liter", 1000},
    {"gallon", 3.785},
    {"fluid ounce", 0.023662},
    {"cup", 0.23662},
    {"teaspoon", 0.0625},
    {"tablespoon", 0.375}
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
        printf("Invalid unit: %s\n", from_unit);
        return 0;
    }
    double conversion_factor = units[i].conversion_factor;
    double result = value * conversion_factor;
    return result;
}

int main() {
    double value = 5.5;  // Value to be converted
    char from_unit[] = "inch";  // Unit to convert from
    char to_unit[] = "centimeter";  // Unit to convert to

    double result = convert(value, from_unit, to_unit);
    printf("Value in centimeters: %f\n", result);

    value = 10.2;  // New value to be converted
    from_unit[0] = '\0';  // Reset from unit to default (inch)
    to_unit[0] = '\0';  // Reset to default (centimeter)

    result = convert(value, from_unit, to_unit);
    printf("Value in inches: %f\n", result);

    return 0;
}