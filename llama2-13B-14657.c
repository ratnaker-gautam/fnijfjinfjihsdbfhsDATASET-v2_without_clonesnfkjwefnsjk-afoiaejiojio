//LLAMA2-13B DATASET v1.0 Category: Unit converter ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define UNIT_MAX 10
#define UNIT_BASE 10

// Define a struct to hold the unit and its value
typedef struct unit {
    char name[20];
    double value;
} unit;

// Define an array to store the units and their values
unit units[UNIT_MAX] = {
    {"second", 1},
    {"minute", 60},
    {"hour", 3600},
    {"day", 86400},
    {"week", 604800},
    {"month", 2592000},
    {"year", 31536000},
    {"mile", 1609.344},
    {"foot", 0.3048},
    {"inch", 0.0254}
};

// Define a function to convert between units
void convert(unit *dest, double value, char *src_unit) {
    int i = 0;
    for (i = 0; i < UNIT_MAX; i++) {
        if (strcmp(units[i].name, src_unit) == 0) {
            dest->value = value * units[i].value / UNIT_BASE;
            break;
        }
    }
    if (i == UNIT_MAX) {
        printf("Invalid unit: %s\n", src_unit);
    }
}

int main() {
    unit dest;
    double value;
    char src_unit[20];

    // Example conversions
    printf("Converting 100 seconds to minutes:\n");
    value = 100;
    strcpy(src_unit, "second");
    convert(&dest, value, src_unit);
    printf("Result: %f minutes\n", dest.value);

    printf("Converting 25 miles to feet:\n");
    value = 25;
    strcpy(src_unit, "mile");
    convert(&dest, value, src_unit);
    printf("Result: %f feet\n", dest.value);

    return 0;
}