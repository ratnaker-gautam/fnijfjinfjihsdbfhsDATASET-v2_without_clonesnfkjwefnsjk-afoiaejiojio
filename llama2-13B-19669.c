//LLAMA2-13B DATASET v1.0 Category: Unit converter ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_UNITS 10

// Structure to store unit conversions
typedef struct {
    char unit[20];    // Unit name (e.g. "cm", "m", "km")
    double factor;    // Conversion factor (e.g. 100, 1000, 1)
} unit_conv_t;

// Array to store unit conversions
unit_conv_t units[MAX_UNITS] = {
    {"cm", 100},   // Centimeters to meters
    {"m", 1000},   // Meters to kilometers
    {"km", 1},    // Kilometers to meters
    {"ft", 3.28084},  // Feet to meters
    {"yd", 0.9144},   // Yards to meters
    {"mi", 1609.34},  // Miles to kilometers
    {"in", 2.54},    // Inches to meters
    {"pt", 0.03048},   // Points to meters
    {"mm", 0.001}    // Millimeters to meters
};

// Function to convert units
double convert_units(double value, char *from_unit, char *to_unit) {
    int i = 0;
    for (i = 0; i < MAX_UNITS; i++) {
        if (strcmp(units[i].unit, from_unit) == 0) {
            break;
        }
    }
    if (i == MAX_UNITS) {
        printf("Error: Invalid unit %s\n", from_unit);
        return 0;
    }
    return value * units[i].factor;
}

int main() {
    double value = 5.0;  // Value to be converted
    char from_unit[] = "cm";  // From unit (e.g. "cm")
    char to_unit[] = "m";   // To unit (e.g. "m")

    // Convert value from centimeters to meters
    double converted_value = convert_units(value, from_unit, to_unit);
    printf("Value in meters: %f\n", converted_value);

    // Convert value from meters to kilometers
    converted_value = convert_units(converted_value, "m", "km");
    printf("Value in kilometers: %f\n", converted_value);

    return 0;
}