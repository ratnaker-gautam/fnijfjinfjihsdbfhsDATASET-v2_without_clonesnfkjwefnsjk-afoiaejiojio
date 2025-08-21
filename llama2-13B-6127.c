//LLAMA2-13B DATASET v1.0 Category: Unit converter ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define MAX_UNITS 10
#define MAX_CONVERSIONS 5

struct unit {
    char name[20];
    double factor;
};

struct conversion {
    char from_unit[20];
    char to_unit[20];
    double factor;
};

int main() {
    srand(time(NULL));

    // Initialize the unit array
    struct unit units[MAX_UNITS] = {
        {"feet", 0.3048},
        {"meters", 1},
        {"kilometers", 1000},
        {"inches", 0.0254},
        {"yards", 0.9144},
        {"centimeters", 0.01},
        {"miles", 1609.344},
        {"millimeters", 0.001},
        {"nanometers", 0.000001}
    };

    // Initialize the conversion array
    struct conversion conversions[MAX_CONVERSIONS] = {
        {"feet", "meters"},
        {"kilometers", "miles"},
        {"centimeters", "inches"},
        {"yards", "meters"},
        {"millimeters", "centimeters"}
    };

    // Prompt the user for input
    printf("Welcome to the Unit Converter!\n");
    printf("Enter a unit to convert: ");
    char unit_input[20];
    fgets(unit_input, 20, stdin);

    // Find the corresponding unit in the unit array
    int unit_index = -1;
    for (int i = 0; i < MAX_UNITS; i++) {
        if (strcmp(units[i].name, unit_input) == 0) {
            unit_index = i;
            break;
        }
    }

    // Check if the unit was found
    if (unit_index == -1) {
        printf("Invalid unit. Please try again.\n");
        return 1;
    }

    // Prompt the user for a conversion
    printf("Enter a conversion to perform (e.g. 'feet to meters'): ");
    char conversion_input[20];
    fgets(conversion_input, 20, stdin);

    // Find the corresponding conversion in the conversion array
    int conversion_index = -1;
    for (int i = 0; i < MAX_CONVERSIONS; i++) {
        if (strcmp(conversions[i].from_unit, conversion_input) == 0) {
            conversion_index = i;
            break;
        }
    }

    // Check if the conversion was found
    if (conversion_index == -1) {
        printf("Invalid conversion. Please try again.\n");
        return 1;
    }

    // Perform the conversion
    double from_unit_value = units[unit_index].factor;
    double to_unit_value = conversions[conversion_index].factor;
    double conversion_value = from_unit_value * to_unit_value;

    // Print the result
    printf("Conversion complete!%s is equal to %f %s.\n",
           conversions[conversion_index].to_unit, conversion_value,
           conversions[conversion_index].from_unit);

    return 0;
}