//LLAMA2-13B DATASET v1.0 Category: Unit converter ; Style: visionary
// Visionary Unit Converter

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_UNITS 10
#define MAX_CONVERSIONS 5

// Structure to store unit and conversion information
typedef struct {
    char unit[20];  // Unit name (e.g. "feet")
    double conversion; // Conversion factor (e.g. 3.28084)
} unit_conversion_t;

// Array to store all available units and conversions
unit_conversion_t units[MAX_UNITS] = {
    {"feet", 3.28084},
    {"yards", 36},
    {"inches", 12},
    {"centimeters", 30.48},
    {"kilometers", 100000}
};

// Function to perform a conversion
double convert(double value, char *from_unit, char *to_unit) {
    int i = 0;
    for (i = 0; i < MAX_UNITS; i++) {
        if (strcmp(from_unit, units[i].unit) == 0) {
            break;
        }
    }
    if (i == MAX_UNITS) {
        printf("Invalid unit: %s\n", from_unit);
        return 0;
    }
    value *= units[i].conversion;
    value /= units[i].conversion;
    return value;
}

int main() {
    double value = 10;
    char from_unit[] = "feet";
    char to_unit[] = "kilometers";

    // Perform a conversion
    value = convert(value, from_unit, to_unit);

    // Print the result
    printf("Value in %s: %f\n", to_unit, value);

    // Perform another conversion
    value = convert(value, "yards", "centimeters");

    // Print the result
    printf("Value in %s: %f\n", "centimeters", value);

    return 0;
}