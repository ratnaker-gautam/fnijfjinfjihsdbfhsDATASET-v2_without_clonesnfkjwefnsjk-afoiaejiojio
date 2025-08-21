//LLAMA2-13B DATASET v1.0 Category: Unit converter ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_UNITS 10

// Structure to store unit conversions
typedef struct {
    char name[20]; // Unit name
    double factor; // Conversion factor
} unit_t;

// Array to store unit conversions
unit_t units[MAX_UNITS] = {
    {"None", 1.0}, // None is the default unit
    {"Second", 1.0 / 3600.0}, // Second to Hour
    {"Minute", 1.0 / 60.0}, // Minute to Hour
    {"Hour", 1.0}, // Hour
    {"Day", 24.0}, // Day to Hour
    {"Kilogram", 1.0 / 1000.0}, // Kilogram to Gram
    {"Gram", 1.0}, // Gram
    {"Meter", 1.0 / 1000.0}, // Meter to Centimeter
    {"Centimeter", 1.0}, // Centimeter
    {"Kilometer", 1.0 / 1000.0 / 1000.0} // Kilometer to Meter
};

// Function to convert a value from one unit to another
double convert(double value, char from_unit[20], char to_unit[20]) {
    int i = 0;
    for (i = 0; i < MAX_UNITS; i++) {
        if (strcmp(from_unit, units[i].name) == 0) {
            break;
        }
    }
    if (i == MAX_UNITS) {
        printf("Invalid unit %s\n", from_unit);
        return 0;
    }
    double factor = units[i].factor;
    for (i = 0; i < MAX_UNITS; i++) {
        if (strcmp(to_unit, units[i].name) == 0) {
            break;
        }
    }
    if (i == MAX_UNITS) {
        printf("Invalid unit %s\n", to_unit);
        return 0;
    }
    return value * factor / units[i].factor;
}

int main() {
    double value = 5.0; // Value to be converted
    char from_unit[] = "Second"; // Unit to convert from
    char to_unit[] = "Hour"; // Unit to convert to

    // Convert value from Second to Hour
    double converted_value = convert(value, from_unit, to_unit);
    printf("Value in Hour: %f\n", converted_value);

    // Convert value from Hour to Second
    converted_value = convert(value, to_unit, from_unit);
    printf("Value in Second: %f\n", converted_value);

    return 0;
}