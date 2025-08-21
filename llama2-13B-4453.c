//LLAMA2-13B DATASET v1.0 Category: Unit converter ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to store unit conversion information
typedef struct {
    char *name;    // Unit name
    double factor;  // Conversion factor
} unit_t;

// Array to store unit conversion information
unit_t units[] = {
    {"m", 1.0}, {"cm", 0.01}, {"mm", 0.001},
    {"km", 1000}, {"mi", 1609.344}, {"ft", 3.28084},
    {"yd", 0.9144}, {"in", 0.027778}, {"pt", 0.001099},
    {"oz", 0.028316}, {"lb", 0.453592}, {"kg", 0.001},
    {"g", 0.001}, {"ton", 1000000}
};

// Function to convert a value from one unit to another
double convert(double value, char *from_unit, char *to_unit) {
    int i = 0;
    for (i = 0; units[i].name; i++) {
        if (strcmp(units[i].name, from_unit) == 0) {
            break;
        }
    }
    if (i == sizeof(units) / sizeof(units[0]) && units[i].name == NULL) {
        printf("Invalid unit: %s\n", from_unit);
        return 0;
    }
    double factor = units[i].factor;
    for (i = 0; i < sizeof(units) / sizeof(units[0]); i++) {
        if (strcmp(units[i].name, to_unit) == 0) {
            break;
        }
    }
    if (i == sizeof(units) / sizeof(units[0]) && units[i].name == NULL) {
        printf("Invalid unit: %s\n", to_unit);
        return 0;
    }
    return value * factor / units[i].factor;
}

int main() {
    double value = 5.0;
    char from_unit[] = "m";
    char to_unit[] = "ft";
    printf("Value in %s is %f\n", from_unit, value);
    value = convert(value, from_unit, to_unit);
    printf("Value in %s is %f\n", to_unit, value);
    return 0;
}