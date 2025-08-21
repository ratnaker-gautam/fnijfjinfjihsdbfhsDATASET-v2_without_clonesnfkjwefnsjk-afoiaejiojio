//LLAMA2-13B DATASET v1.0 Category: Unit converter ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_UNITS 5
#define MAX_CONVERTIONS 10

// Define the units and their conversions
struct unit {
    char name[20];
    double factor;
};

struct conversion {
    char from_unit[20];
    char to_unit[20];
    double factor;
};

// Define the unit and conversion arrays
static struct unit units[MAX_UNITS] = {
    {"m", 1.0},
    {"cm", 0.01},
    {"mm", 0.001},
    {"km", 1000},
    {"mi", 1609.34}
};

static struct conversion conversions[MAX_CONVERTIONS] = {
    {"m", "cm", 0.01},
    {"cm", "mm", 0.001},
    {"mm", "km", 0.00001},
    {"km", "mi", 0.000621371},
    {"mi", "m", 1609.34}
};

// Function to print the units and conversions
void print_units(void) {
    int i;
    for (i = 0; i < MAX_UNITS; i++) {
        printf("%s (%f)\n", units[i].name, units[i].factor);
    }
}

// Function to convert between units
void convert(char from_unit[20], char to_unit[20], double value) {
    int from_index = -1;
    int to_index = -1;

    // Find the index of the from unit and the to unit in the arrays
    for (int i = 0; i < MAX_UNITS; i++) {
        if (strcmp(units[i].name, from_unit) == 0) {
            from_index = i;
        }
        if (strcmp(units[i].name, to_unit) == 0) {
            to_index = i;
            break;
        }
    }

    // Check if the conversion is valid
    if (from_index == -1 || to_index == -1) {
        printf("Invalid unit: %s to %s\n", from_unit, to_unit);
        return;
    }

    // Calculate the conversion factor
    double factor = units[to_index].factor / units[from_index].factor;

    // Print the conversion
    printf("%.2f %s is equal to %.2f %s\n", value, from_unit, value * factor, to_unit);
}

int main(void) {
    print_units();

    // Example conversions
    convert("m", "cm", 5.0);
    convert("cm", "mm", 2.5);
    convert("mm", "km", 0.005);
    convert("km", "mi", 0.000621371);
    convert("mi", "m", 1609.34);

    return 0;
}