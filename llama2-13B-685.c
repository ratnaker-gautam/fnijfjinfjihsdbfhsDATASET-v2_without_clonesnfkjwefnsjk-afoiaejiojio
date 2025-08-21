//LLAMA2-13B DATASET v1.0 Category: Unit converter ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Declare the unit types and their corresponding values
typedef struct {
    char *name;
    double value;
} Unit;

#define UNIT_COUNT 7

Unit units[UNIT_COUNT] = {
    {"m", 1},
    {"cm", 0.01},
    {"mm", 0.001},
    {"km", 1000},
    {"mi", 1609.34},
    {"ft", 3.28084},
    {"in", 0.0254}
};

// Function to convert between units
void convert(double value, char *from_unit, char *to_unit) {
    double converted_value = value;
    int i = 0;

    for (i = 0; i < UNIT_COUNT; i++) {
        if (strcmp(from_unit, units[i].name) == 0) {
            converted_value = converted_value * units[i].value;
            break;
        }
    }

    for (i = 0; i < UNIT_COUNT; i++) {
        if (strcmp(to_unit, units[i].name) == 0) {
            converted_value = converted_value / units[i].value;
            break;
        }
    }

    printf("Conversion complete! Value in %s is %f\n", to_unit, converted_value);
}

int main() {
    double value = 5.5;
    char from_unit[] = "m";
    char to_unit[] = "ft";

    convert(value, from_unit, to_unit);

    return 0;
}