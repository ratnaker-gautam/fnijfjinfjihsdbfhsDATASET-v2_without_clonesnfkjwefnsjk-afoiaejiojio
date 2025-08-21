//LLAMA2-13B DATASET v1.0 Category: Unit converter ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define UNIT_CONVERTER_MAX_UNITS 10
#define UNIT_CONVERTER_MAX_CONVERSIONS 5

// Structure to hold a unit and its conversion factors
typedef struct unit {
    char name[20];
    double conversion[UNIT_CONVERTER_MAX_CONVERSIONS];
} unit;

// Array to hold all the units
unit units[UNIT_CONVERTER_MAX_UNITS] = {
    {"second", {1, 1, 1, 1, 1, 1, 1, 1, 1, 1}},
    {"minute", {60, 1, 1, 1, 1, 1, 1, 1, 1, 1}},
    {"hour", {3600, 1, 1, 1, 1, 1, 1, 1, 1, 1}},
    {"day", {86400, 1, 1, 1, 1, 1, 1, 1, 1, 1}},
    {"week", {604800, 1, 1, 1, 1, 1, 1, 1, 1, 1}},
    {"month", {2629744, 1, 1, 1, 1, 1, 1, 1, 1, 1}},
    {"year", {31536000, 1, 1, 1, 1, 1, 1, 1, 1, 1}}
};

// Function to convert a unit
void convert_unit(unit *u, double value) {
    int i;
    for (i = 0; i < UNIT_CONVERTER_MAX_CONVERSIONS; i++) {
        if (u->conversion[i] == 0) break;
        if (value >= u->conversion[i]) {
            value -= u->conversion[i-1];
            u->conversion[i] = u->conversion[i-1];
            u->conversion[i-1] = 0;
            break;
        }
    }
    u->conversion[i] = value;
}

// Function to print the conversions
void print_conversions(unit *u, double value) {
    int i;
    for (i = 0; i < UNIT_CONVERTER_MAX_CONVERSIONS; i++) {
        if (u->conversion[i] > 0) {
            printf("%.2f %s = %.2f %s\n", value, u->name, u->conversion[i], u->name);
        }
    }
}

int main() {
    double value;
    unit *u;

    // Initialize the units array
    for (int i = 0; i < UNIT_CONVERTER_MAX_UNITS; i++) {
        units[i].name[0] = '\0';
    }

    // Get the first unit from the user
    printf("Enter a unit: ");
    scanf("%s", units[0].name);

    // Get the value from the user
    printf("Enter a value: ");
    scanf("%lf", &value);

    // Convert the value to the selected unit
    u = &units[0];
    convert_unit(u, value);

    // Print the conversions
    print_conversions(u, value);

    // Get the next unit from the user
    printf("Next unit: ");
    scanf("%s", units[1].name);

    // Repeat the conversion and printing process
    for (int i = 1; i < UNIT_CONVERTER_MAX_UNITS; i++) {
        convert_unit(u, value);
        print_conversions(u, value);
    }

    return 0;
}