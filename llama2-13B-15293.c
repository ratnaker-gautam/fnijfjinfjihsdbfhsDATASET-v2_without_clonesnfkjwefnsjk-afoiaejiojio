//LLAMA2-13B DATASET v1.0 Category: Unit converter ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_UNITS 10
#define MAX_CONVERSIONS 5

// Structure to hold unit information
typedef struct {
    char name[20];   // Unit name
    double factor;   // Conversion factor
} unit_t;

// Array to hold all available units
unit_t units[MAX_UNITS] = {
    {"m", 1.0},
    {"cm", 0.01},
    {"mm", 0.001},
    {"km", 1000.0},
    {"ft", 0.3048},
    {"in", 0.0254},
    {"yd", 0.09144},
    {"mi", 1609.344},
    {"gal", 0.001},
    {"lt", 0.001}
};

// Function to convert a value from one unit to another
double convert_unit(double value, char from_unit[20], char to_unit[20]) {
    int from_index = 0;
    int to_index = 0;

    for (int i = 0; i < MAX_UNITS; i++) {
        if (strcmp(from_unit, units[i].name) == 0) {
            from_index = i;
            break;
        }
    }

    for (int i = 0; i < MAX_UNITS; i++) {
        if (strcmp(to_unit, units[i].name) == 0) {
            to_index = i;
            break;
        }
    }

    return value * units[from_index].factor / units[to_index].factor;
}

int main() {
    srand(time(NULL)); // Add some randomness to the program

    double value = (double)rand() / RAND_MAX; // Generate a random value

    char from_unit[20];
    char to_unit[20];

    // Generate a random unit to convert from and to
    for (int i = 0; i < MAX_UNITS; i++) {
        if (rand() % 2) { // Randomly select a unit from the array
            from_unit[0] = units[i].name[0];
            to_unit[0] = units[i].name[0];
        } else {
            from_unit[0] = units[i].name[1];
            to_unit[0] = units[i].name[1];
        }
        break;
    }

    double converted_value = convert_unit(value, from_unit, to_unit);

    printf("Value in %s is %f\n", to_unit, converted_value);

    return 0;
}