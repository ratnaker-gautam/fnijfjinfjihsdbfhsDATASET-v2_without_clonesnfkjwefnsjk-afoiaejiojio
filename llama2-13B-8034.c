//LLAMA2-13B DATASET v1.0 Category: Unit converter ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_UNITS 5
#define MAX_CONVERSIONS 5

// Structure to hold unit information
typedef struct {
    char name[20];
    double conversion_factor;
} unit_t;

// Array to hold all available units
unit_t units[MAX_UNITS] = {
    {"meter", 1.0},
    {"kilometer", 1000.0},
    {"centimeter", 0.01},
    {" millimeter", 0.001},
    {"yard", 0.9144}
};

// Function to perform a conversion
double convert(double value, char *from_unit, char *to_unit) {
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
    double conversion_factor = units[i].conversion_factor;
    double result = value * conversion_factor;
    sprintf(to_unit, "%.2f %s", result, units[i].name);
    return result;
}

int main() {
    double value = 45.6;
    char from_unit[] = "meter";
    char to_unit[] = "centimeter";

    // Perform the conversion
    double result = convert(value, from_unit, to_unit);
    printf("%.2f %s\n", result, to_unit);

    // Perform another conversion
    value = 23.4;
    from_unit[0] = 'y';
    to_unit[0] = 'm';
    result = convert(value, from_unit, to_unit);
    printf("%.2f %s\n", result, to_unit);

    return 0;
}