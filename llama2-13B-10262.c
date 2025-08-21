//LLAMA2-13B DATASET v1.0 Category: Unit converter ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_UNITS 5
#define MAX_CONVERTIONS 10

// Structure to hold unit information
typedef struct {
    char name[20];
    double conversion_factor;
} unit_t;

// Array to hold all units
unit_t units[MAX_UNITS] = {
    {"meter", 1.0},
    {"kilometer", 1000.0},
    {"foot", 0.3048},
    {"yard", 0.9144},
    {"inch", 0.0254}
};

// Function to convert a value from one unit to another
double convert(double value, char from_unit[20], char to_unit[20]) {
    int from_index = 0;
    int to_index = 0;
    double conversion_factor = 1.0;

    for (int i = 0; i < MAX_UNITS; i++) {
        if (strcmp(from_unit, units[i].name) == 0) {
            from_index = i;
            break;
        }
    }

    for (int i = 0; i < MAX_UNITS; i++) {
        if (strcmp(to_unit, units[i].name) == 0) {
            to_index = i;
            break;
        }
    }

    if (from_index == to_index) {
        return value; // No conversion needed
    }

    conversion_factor = units[to_index].conversion_factor / units[from_index].conversion_factor;

    return value * conversion_factor;
}

int main() {
    double value = 10.5;
    char from_unit[] = "meter";
    char to_unit[] = "foot";

    printf("Value in meter: %f\n", value);
    value = convert(value, from_unit, to_unit);
    printf("Value in foot: %f\n", value);

    return 0;
}