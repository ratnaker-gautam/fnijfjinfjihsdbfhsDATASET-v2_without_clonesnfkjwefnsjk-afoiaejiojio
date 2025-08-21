//LLAMA2-13B DATASET v1.0 Category: Unit converter ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_UNITS 10
#define MAX_CONVERSIONS 5

typedef struct unit {
    char name[20];
    double factor;
} unit_t;

typedef struct conversion {
    char from_unit[20];
    char to_unit[20];
    double factor;
} conversion_t;

unit_t units[MAX_UNITS] = {
    {"meter", 1.0},
    {"kilometer", 1000.0},
    {"foot", 0.3048},
    {"inch", 0.0254},
    {"yard", 0.9144},
    {"mile", 1609.344}
};

conversion_t conversions[MAX_CONVERSIONS] = {
    {"meter", "foot", 3.28084},
    {"kilometer", "mile", 0.621371},
    {"foot", "inch", 12},
    {"inch", "yard", 0.0833333},
    {"yard", "mile", 0.0166667}
};

int main() {
    int i, j;
    char input[50];
    double output;

    printf("Welcome to the Unit Converter!\n");

    do {
        printf("Enter a unit to convert: ");
        fgets(input, 50, stdin);

        for (i = 0; i < MAX_UNITS; i++) {
            if (strcmp(input, units[i].name) == 0) {
                break;
            }
        }

        if (i == MAX_UNITS) {
            printf("Invalid unit. Please enter a valid unit.\n");
            continue;
        }

        for (j = 0; j < MAX_CONVERSIONS; j++) {
            if (strcmp(input, conversions[j].from_unit) == 0) {
                output = conversions[j].factor * units[i].factor;
                printf("Result: %f %s\n", output, conversions[j].to_unit);
                break;
            }
        }

        if (j == MAX_CONVERSIONS) {
            printf("Invalid conversion. Please enter a valid conversion.\n");
        }
    } while (1);

    return 0;
}