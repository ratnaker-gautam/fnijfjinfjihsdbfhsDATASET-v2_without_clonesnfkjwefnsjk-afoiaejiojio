//LLAMA2-13B DATASET v1.0 Category: Unit converter ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define MAX_UNITS 10
#define MAX_CONVERTIONS 5

typedef struct unit {
    char name[20];
    double factor;
} Unit;

typedef struct conversion {
    char from_unit[20];
    char to_unit[20];
    double factor;
} Conversion;

Unit units[MAX_UNITS] = {
    {"meter", 1.0},
    {"kilometer", 1000.0},
    {"foot", 0.3048},
    {"yard", 0.9144},
    {"mile", 1609.344},
    {"inch", 0.0254},
    {"centimeter", 0.01},
    {"millimeter", 0.001},
    {"kilogram", 1000.0},
    {"gram", 0.001},
    {"ounce", 0.0283495}
};

Conversion conversions[MAX_CONVERTIONS] = {
    {"meter", "foot", 3.28084},
    {"kilometer", "mile", 0.621371},
    {"foot", "yard", 0.9144},
    {"yard", "meter", 0.9144},
    {"mile", "kilometer", 1.60934},
    {"inch", "centimeter", 2.54},
    {"centimeter", "millimeter", 0.01},
    {"kilogram", "gram", 1000.0},
    {"gram", "ounce", 0.0283495}
};

int main() {
    int i, j, k;
    char input_unit[20];
    char output_unit[20];
    double input_value, output_value;

    // Initialize the unit and conversion arrays
    for (i = 0; i < MAX_UNITS; i++) {
        units[i].factor = 1.0;
    }
    for (i = 0; i < MAX_CONVERTIONS; i++) {
        conversions[i].factor = 1.0;
    }

    // Loop until the user quits
    while (1) {
        // Print the main menu
        printf("Welcome to the Unit Converter! \n");
        printf("Select a unit of measurement: ");

        // Get the user's input
        fgets(input_unit, 20, stdin);

        // Check if the input is valid
        for (i = 0; i < MAX_UNITS; i++) {
            if (strcmp(input_unit, units[i].name) == 0) {
                break;
            }
        }
        if (i == MAX_UNITS) {
            printf("Invalid input. Please enter a valid unit of measurement.\n");
            continue;
        }

        // Get the user's value
        printf("Enter a value: ");
        scanf("%lf", &input_value);

        // Calculate the conversion factors
        for (j = 0; j < MAX_CONVERTIONS; j++) {
            if (strcmp(input_unit, conversions[j].from_unit) == 0) {
                break;
            }
        }
        if (j == MAX_CONVERTIONS) {
            printf("Invalid input. Please enter a valid unit of measurement.\n");
            continue;
        }
        output_value = input_value * conversions[j].factor;

        // Print the output
        printf("The value of %s is %lf %s.\n", input_unit, output_value, conversions[j].to_unit);

        // Ask the user if they want to continue
        printf("Do you want to continue? (y/n): ");
        scanf(" %c", &k);

        // Check if the user wants to continue
        if (k == 'n') {
            break;
        }
    }

    return 0;
}