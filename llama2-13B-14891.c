//LLAMA2-13B DATASET v1.0 Category: Unit converter ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_UNITS 10
#define MAX_INPUT_LENGTH 256

// Structure to store unit information
typedef struct {
    char *name;
    double conversion_factor;
} unit_t;

// Array to store unit information
unit_t units[MAX_UNITS] = {
    {"m", 1.0},
    {"cm", 0.01},
    {"mm", 0.001},
    {"km", 1000.0},
    {"mi", 1609.344},
    {"ft", 0.3048},
    {"in", 0.0254},
    {"yd", 0.01097},
    {"yd", 0.01097},
    {"lb", 0.453592}
};

// Function to perform unit conversion
double convert_unit(double value, char *from_unit, char *to_unit) {
    int i = 0;
    for (i = 0; i < MAX_UNITS; i++) {
        if (strcmp(units[i].name, from_unit) == 0) {
            break;
        }
    }
    if (i == MAX_UNITS) {
        printf("Invalid input unit\n");
        return 0;
    }
    double conversion_factor = units[i].conversion_factor;
    if (strcmp(to_unit, "m") == 0) {
        conversion_factor = conversion_factor * 1000;
    } else if (strcmp(to_unit, "cm") == 0) {
        conversion_factor = conversion_factor * 100;
    } else if (strcmp(to_unit, "mm") == 0) {
        conversion_factor = conversion_factor * 10;
    } else if (strcmp(to_unit, "km") == 0) {
        conversion_factor = conversion_factor / 1000;
    } else if (strcmp(to_unit, "mi") == 0) {
        conversion_factor = conversion_factor * 1609.344;
    } else if (strcmp(to_unit, "ft") == 0) {
        conversion_factor = conversion_factor * 3.28084;
    } else if (strcmp(to_unit, "in") == 0) {
        conversion_factor = conversion_factor * 0.0254;
    } else if (strcmp(to_unit, "yd") == 0) {
        conversion_factor = conversion_factor * 0.01097;
    } else if (strcmp(to_unit, "lb") == 0) {
        conversion_factor = conversion_factor / 2.20462;
    }
    return conversion_factor * value;
}

int main() {
    double value = 5.5;
    char from_unit[] = "ft";
    char to_unit[] = "m";
    double converted_value = convert_unit(value, from_unit, to_unit);
    printf("Original value: %f\n", value);
    printf("Converted value: %f\n", converted_value);
    return 0;
}