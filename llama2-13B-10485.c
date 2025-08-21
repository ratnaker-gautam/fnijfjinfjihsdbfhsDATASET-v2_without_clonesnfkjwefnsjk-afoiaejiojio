//LLAMA2-13B DATASET v1.0 Category: Unit converter ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_UNITS 10
#define MAX_CONVERSIONS 5

// Define the units and their symbols
struct unit {
    char symbol[5];
    double factor;
};

struct unit units[MAX_UNITS] = {
    {"m", 1.0},
    {"cm", 0.01},
    {"mm", 0.001},
    {"km", 1000},
    {"ft", 0.3048},
    {"in", 0.0254},
    {"yd", 0.09144},
    {"mi", 1609.344},
    {"lb", 0.453592},
    {"oz", 0.0283495}
};

// Define the conversion arrays
struct conversion {
    char from[5];
    char to[5];
    double factor;
};

struct conversion conversions[MAX_CONVERSIONS] = {
    {"ft", "in"},
    {"yd", "ft"},
    {"lb", "oz"},
    {"oz", "lb"},
    {"in", "ft"},
    {"ft", "yd"},
    {"yd", "mi"},
    {"lb", "oz"},
    {"oz", "lb"}
};

int main() {
    // Declare the input and output variables
    double input, output;
    char unit_from[5], unit_to[5];

    // Set the starting time
    clock_t start_time = clock();

    // Main conversion loop
    for (int i = 0; i < MAX_CONVERSIONS; i++) {
        // Get the input value and unit
        printf("Enter a value and unit (e.g. 5 ft): ");
        scanf("%lf %s", &input, unit_from);

        // Convert the input value to the current unit
        for (int j = 0; j < MAX_UNITS; j++) {
            if (strcmp(unit_from, units[j].symbol) == 0) {
                input *= units[j].factor;
                break;
            }
        }

        // Print the converted value and unit
        printf("The value is now %lf %s\n", input, unit_to);

        // Get the next conversion request
        printf("Convert %s to %s? (y/n): ", unit_from, unit_to);
        char response = getchar();

        // If the user enters "y", proceed with the next conversion
        if (response == 'y' || response == 'Y') {
            // Get the next conversion request
            printf("Enter the next value and unit (e.g. 5 ft): ");
            scanf("%lf %s", &input, unit_from);

            // Repeat the conversion process
            convert(input, unit_from, unit_to);
        }
    }

    // Print the end time
    clock_t end_time = clock();
    double elapsed_time = difftime(end_time, start_time);
    printf("Time taken: %f seconds\n", elapsed_time);

    return 0;
}

// Define the conversion function
void convert(double input, char unit_from[5], char unit_to[5]) {
    // Find the conversion factor for the given unit pair
    for (int i = 0; i < MAX_CONVERSIONS; i++) {
        if (strcmp(conversions[i].from, unit_from) == 0 &&
                strcmp(conversions[i].to, unit_to) == 0) {
            input *= conversions[i].factor;
            break;
        }
    }

    // Print the converted value and unit
    printf("The value is now %lf %s\n", input, unit_to);
}