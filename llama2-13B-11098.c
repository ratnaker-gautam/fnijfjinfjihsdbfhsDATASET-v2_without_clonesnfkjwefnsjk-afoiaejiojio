//LLAMA2-13B DATASET v1.0 Category: Unit converter ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define a struct to hold the unit conversion information
typedef struct {
    char name[20];  // Unit name (e.g. "cm", "m", "km")
    double factor;  // Conversion factor (e.g. 100, 0.1, 0.01)
} unit_t;

// Define an array to store the unit conversion information
unit_t units[] = {
    {"cm", 100.0},
    {"m", 1000.0},
    {"km", 100000.0},
    {"mm", 0.1},
    {"cm", 0.01},
    {"m", 0.001},
    {"km", 0.00001}
};

// Define a function to perform the unit conversion
double convert(double value, char *from_unit, char *to_unit) {
    int i = 0;
    for (i = 0; i < sizeof(units) / sizeof(units[0]); i++) {
        if (strcmp(from_unit, units[i].name) == 0) {
            break;
        }
    }
    if (i == sizeof(units) / sizeof(units[0])) {
        printf("Invalid unit %s\n", from_unit);
        return 0;
    }
    value *= units[i].factor;
    return value;
}

int main() {
    double value = 10.5;
    char from_unit[] = "cm";
    char to_unit[] = "m";

    // Perform the unit conversion
    value = convert(value, from_unit, to_unit);

    // Print the result
    printf("Value in meters: %f\n", value);

    return 0;
}