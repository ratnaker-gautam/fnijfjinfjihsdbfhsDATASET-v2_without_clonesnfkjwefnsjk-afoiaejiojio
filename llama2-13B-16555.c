//LLAMA2-13B DATASET v1.0 Category: Unit converter ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_UNITS 10
#define MAX_CONVERSIONS 5

// Structure to hold unit information
typedef struct {
    char name[20];  // Unit name
    double factor;  // Conversion factor
} unit_t;

// Array to hold all available units
unit_t units[MAX_UNITS] = {
    {"meter", 1.0},
    {"centimeter", 0.01},
    {"kilometer", 1000.0},
    {"inch", 0.0254},
    {"foot", 0.3048},
    {"yard", 0.9144},
    {"mile", 1609.344},
    {" millimeter", 0.001},
    {"micrometer", 0.000001},
    {"nanometer", 0.0000001}
};

// Function to convert a value from one unit to another
double convert(double value, char from_unit[20], char to_unit[20]) {
    int i = 0;
    for (i = 0; i < MAX_UNITS; i++) {
        if (strcmp(from_unit, units[i].name) == 0) {
            break;
        }
    }
    if (i == MAX_UNITS) {
        printf("Invalid unit %s\n", from_unit);
        return 0;
    }
    for (i = 0; i < MAX_UNITS; i++) {
        if (strcmp(to_unit, units[i].name) == 0) {
            break;
        }
    }
    if (i == MAX_UNITS) {
        printf("Invalid unit %s\n", to_unit);
        return 0;
    }
    return value * units[i].factor / units[i - 1].factor;
}

int main() {
    double value = 5.0;
    char from_unit[] = "meter";
    char to_unit[] = "inch";

    printf("Value in meter: %f\n", value);
    value = convert(value, from_unit, to_unit);
    printf("Value in inch: %f\n", value);

    return 0;
}