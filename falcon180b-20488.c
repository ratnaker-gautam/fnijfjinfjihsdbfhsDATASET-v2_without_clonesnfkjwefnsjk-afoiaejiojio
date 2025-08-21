//Falcon-180B DATASET v1.0 Category: Unit converter ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include <ctype.h>

#define NUM_UNITS 8
#define MAX_INPUT_LENGTH 100

struct unit {
    char *name;
    char *abbreviation;
    double factor;
};

struct unit units[NUM_UNITS] = {
    {"meters", "m", 1.0},
    {"centimeters", "cm", 0.01},
    {"millimeters", "mm", 0.001},
    {"kilograms", "kg", 1.0},
    {"grams", "g", 0.001},
    {"liters", "l", 1.0},
    {"milliliters", "ml", 0.001},
    {"degrees Celsius", "C", 1.0}
};

int main() {
    char input[MAX_INPUT_LENGTH];
    char *token;
    struct unit *from_unit, *to_unit;
    double value, result;

    printf("Welcome to the Unit Converter!\n");
    printf("Enter a value and the units you want to convert from and to:\n");
    printf("For example: 10 meters to centimeters\n");
    fgets(input, MAX_INPUT_LENGTH, stdin);

    // Split input into tokens
    token = strtok(input, " ");
    from_unit = NULL;
    to_unit = NULL;
    while (token!= NULL) {
        if (from_unit == NULL && to_unit == NULL) {
            for (int i = 0; i < NUM_UNITS; i++) {
                if (strcmp(units[i].abbreviation, token) == 0) {
                    from_unit = &units[i];
                }
            }
        } else if (to_unit == NULL) {
            for (int i = 0; i < NUM_UNITS; i++) {
                if (strcmp(units[i].abbreviation, token) == 0) {
                    to_unit = &units[i];
                }
            }
        } else {
            printf("Error: Invalid input\n");
            return 1;
        }
        token = strtok(NULL, " ");
    }

    if (from_unit == NULL || to_unit == NULL) {
        printf("Error: Invalid input\n");
        return 1;
    }

    // Convert input value to number
    value = strtod(input, NULL);

    // Convert from one unit to another
    result = (value * from_unit->factor) / to_unit->factor;

    // Print result
    printf("%.2f %s is equal to %.2f %s\n", value, from_unit->name, result, to_unit->name);

    return 0;
}