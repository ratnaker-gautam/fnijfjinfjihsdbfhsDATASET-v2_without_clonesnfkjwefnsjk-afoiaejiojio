//LLAMA2-13B DATASET v1.0 Category: Unit converter ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_UNITS 10
#define MAX_CONVERTIONS 5

// Structure to store unit information
typedef struct {
    char *name;
    double factor;
} unit_t;

// Array to store unit information
unit_t units[MAX_UNITS] = {
    {"inch", 2.54},
    {"foot", 12.0},
    {"yard", 36.0},
    {"mile", 1760.0},
    {"centimeter", 0.01},
    {"meter", 100.0},
    {"kilometer", 100000.0},
    {"gram", 0.001},
    {"kilogram", 1000.0},
    {"ounce", 0.0283495},
    {"pound", 453.592}
};

// Function to convert a value from one unit to another
double convert(double value, char from_unit[], char to_unit[]) {
    double factor = 1.0;
    int i = 0;

    for (i = 0; i < MAX_UNITS; i++) {
        if (strcmp(from_unit, units[i].name) == 0) {
            factor = units[i].factor;
            break;
        }
    }

    for (i = 0; i < MAX_UNITS; i++) {
        if (strcmp(to_unit, units[i].name) == 0) {
            return value * factor / units[i].factor;
        }
    }

    return 0.0; // Should never reach this point
}

int main() {
    double value = 10.0;
    char from_unit[] = "inch";
    char to_unit[] = "kilometer";

    printf("Value in inches: %f\n", value);
    printf("Value in kilometers: %f\n", convert(value, from_unit, to_unit));

    return 0;
}