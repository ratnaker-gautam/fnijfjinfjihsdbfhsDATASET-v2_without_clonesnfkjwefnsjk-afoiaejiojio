//LLAMA2-13B DATASET v1.0 Category: Unit converter ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the unit types and their conversion factors
typedef struct {
    char *name;
    double factor;
} unit_type;

unit_type units[] = {
    {"meter", 1.0},
    {"kilometer", 1000.0},
    {"centimeter", 0.01},
    {" millimeter", 0.001},
    {"foot", 0.3048},
    {"yard", 0.9144},
    {"mile", 1609.344},
    {"inch", 0.0254},
    {"pound", 0.453592}
};

int main() {
    // Declare variables to store user input and output
    double input_value;
    char input_unit[20];
    char output_unit[20];

    // Print the menu of available unit conversions
    printf("Welcome to the Unit Converter!\n");
    printf("Available units:\n");
    for (int i = 0; i < sizeof(units) / sizeof(units[0]); i++) {
        printf("%s (%f)\n", units[i].name, units[i].factor);
    }

    // Get the user's input value and unit
    printf("Enter a value and a unit (e.g. '5 feet' or '12 inches'): ");
    scanf("%lf %s", &input_value, input_unit);

    // Convert the input value to the chosen unit
    for (int i = 0; i < sizeof(units) / sizeof(units[0]); i++) {
        if (strcmp(input_unit, units[i].name) == 0) {
            input_value *= units[i].factor;
            break;
        }
    }

    // Print the converted value and unit
    printf("Your value in %s is %f\n", output_unit, input_value);

    // Ask the user if they want to convert again
    printf("Do you want to convert another value? (y/n): ");
    char answer = getchar();

    // Loop until the user says no
    while (answer == 'y' || answer == 'Y') {
        // Get the next input value and unit
        printf("Enter a value and a unit (e.g. '5 feet' or '12 inches'): ");
        scanf("%lf %s", &input_value, input_unit);

        // Convert the input value to the chosen unit
        for (int i = 0; i < sizeof(units) / sizeof(units[0]); i++) {
            if (strcmp(input_unit, units[i].name) == 0) {
                input_value *= units[i].factor;
                break;
            }
        }

        // Print the converted value and unit
        printf("Your value in %s is %f\n", output_unit, input_value);

        // Ask the user if they want to convert again
        printf("Do you want to convert another value? (y/n): ");
        answer = getchar();
    }

    return 0;
}