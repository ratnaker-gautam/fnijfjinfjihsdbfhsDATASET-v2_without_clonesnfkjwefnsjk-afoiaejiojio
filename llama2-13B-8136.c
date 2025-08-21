//LLAMA2-13B DATASET v1.0 Category: Unit converter ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_UNITS 5
#define MAX_CONVERSIONS 10

typedef struct {
    char *name;
    double factor;
} Unit;

 Unit units[MAX_UNITS] = {
    {"mm", 0.01},
    {"cm", 0.001},
    {"m", 0.0001},
    {"km", 0.00001},
    {"in", 0.0254},
    {"ft", 0.03048},
    {"yd", 0.09144},
    {"mi", 0.000621371}
};

int main() {
    int choice;
    double value;
    char unit_from[20];
    char unit_to[20];

    printf("Welcome to UnitConverter!\n");

    do {
        printf("Choose a unit to convert from: ");
        fgets(unit_from, 20, stdin);
        printf("Choose a unit to convert to: ");
        fgets(unit_to, 20, stdin);

        // Check if the input is valid
        for (int i = 0; i < MAX_UNITS; i++) {
            if (strcmp(unit_from, units[i].name) == 0) {
                value = units[i].factor;
                break;
            }
        }

        if (value == 0) {
            printf("Invalid input. Please try again.\n");
            continue;
        }

        // Perform the conversion
        for (int i = 0; i < MAX_CONVERSIONS; i++) {
            if (strcmp(unit_to, units[i].name) == 0) {
                value *= units[i].factor;
                break;
            }
        }

        printf("Result: %f %s\n", value, unit_to);
    } while (1);

    return 0;
}