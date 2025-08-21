//LLAMA2-13B DATASET v1.0 Category: Unit converter ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define UNIT_CONVERTER_MAX_UNITS 10
#define UNIT_CONVERTER_MAX_CONVERSIONS 5

// Define the units and their conversions
typedef struct {
    char *name;
    double factor;
} unit_t;

unit_t units[] = {
    {"cm", 10.0},
    {"m", 100.0},
    {"km", 100000.0},
    {"mm", 0.1},
    {"in", 2.54},
    {"ft", 12.0},
    {"yd", 36.0},
    {"mi", 1609.34},
    {"pt", 0.0625},
    {"pc", 0.3048}
};

// Define the function to convert one unit to another
double convert_unit(unit_t from, unit_t to) {
    return from.factor * to.factor;
}

int main() {
    // Initialize the unit and conversion arrays
    unit_t units[UNIT_CONVERTER_MAX_UNITS];
    double conversions[UNIT_CONVERTER_MAX_CONVERSIONS][UNIT_CONVERTER_MAX_UNITS];

    // Populate the unit and conversion arrays
    for (int i = 0; i < UNIT_CONVERTER_MAX_UNITS; i++) {
        units[i].name = (i % 2) ? "inch" : "centimeter";
        units[i].factor = (i % 2) ? 2.54 : 10.0;
    }

    for (int i = 0; i < UNIT_CONVERTER_MAX_CONVERSIONS; i++) {
        for (int j = 0; j < UNIT_CONVERTER_MAX_UNITS; j++) {
            conversions[i][j] = convert_unit(units[j], units[i]);
        }
    }

    // Print the conversions
    for (int i = 0; i < UNIT_CONVERTER_MAX_CONVERSIONS; i++) {
        printf("%s to %s: %f\n", units[i].name, units[i].name, conversions[i][0]);
    }

    return 0;
}