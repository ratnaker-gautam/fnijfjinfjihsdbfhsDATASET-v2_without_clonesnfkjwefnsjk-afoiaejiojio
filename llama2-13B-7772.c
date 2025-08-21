//LLAMA2-13B DATASET v1.0 Category: Unit converter ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define UNIT_CONVERTER_MAX_LENGTH 256

// Define the units to convert
typedef struct {
    char name[UNIT_CONVERTER_MAX_LENGTH];
    double factor;
} unit_t;

// Define the conversion table
unit_t units[] = {
    {"", 1.0},
    {"m", 1000.0},
    {"cm", 0.01},
    {"mm", 0.001},
    {"km", 1000000.0},
    {"mi", 1609.344},
    {"yd", 0.9144},
    {"ft", 0.3048},
    {"in", 0.0254}
};

// Define the conversion function
double convert_unit(double value, char* from_unit, char* to_unit) {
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
    value *= units[i].factor;
    return value;
}

int main() {
    double value = 5.5;
    char from_unit[] = "m";
    char to_unit[] = "ft";

    value = convert_unit(value, from_unit, to_unit);
    printf("Value in feet: %f\n", value);

    from_unit[0] = 'y';
    to_unit[0] = 'm';
    value = convert_unit(value, from_unit, to_unit);
    printf("Value in meters: %f\n", value);

    return 0;
}