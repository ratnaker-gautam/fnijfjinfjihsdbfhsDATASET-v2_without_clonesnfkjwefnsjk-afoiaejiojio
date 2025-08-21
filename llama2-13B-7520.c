//LLAMA2-13B DATASET v1.0 Category: Unit converter ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_UNITS 5
#define MAX_CONVERSIONS 5

typedef struct unit {
    const char *name;
    double factor;
} Unit;

typedef struct conversion {
    const char *from_unit;
    const char *to_unit;
    double factor;
} Conversion;

// Function to convert a value from one unit to another
double convert(double value, Unit from_unit, Unit to_unit) {
    double factor = 1;
    for (int i = 0; i < MAX_CONVERSIONS; i++) {
        if (from_unit.name == to_unit.name) {
            break;
        }
        factor *= from_unit.factor / to_unit.factor;
        from_unit = to_unit;
    }
    return value * factor;
}

// Function to print the conversions
void print_conversions(Conversion conversions[]) {
    for (int i = 0; i < MAX_CONVERSIONS; i++) {
        printf("%s (%s) = %f\n", conversions[i].from_unit, conversions[i].to_unit, conversions[i].factor);
    }
}

int main() {
    Unit units[MAX_UNITS] = {
        {"m", 1},
        {"cm", 0.01},
        {"km", 1000},
        {"mm", 0.001},
        {"ft", 0.3048}
    };

    Conversion conversions[MAX_CONVERSIONS] = {
        {"m", "cm", 1},
        {"cm", "mm", 0.01},
        {"mm", "km", 0.001},
        {"km", "ft", 0.001},
        {"ft", "m", 0.3048}
    };

    double value = 5.5;
    for (int i = 0; i < MAX_UNITS; i++) {
        value = convert(value, units[i], units[i]);
        print_conversions(conversions);
    }

    return 0;
}