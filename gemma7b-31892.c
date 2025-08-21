//Gemma-7B DATASET v1.0 Category: Unit converter ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define a structure to store unit conversion factors
typedef struct UnitConversionFactor {
    char unit_from[20];
    char unit_to[20];
    double conversion_factor;
} UnitConversionFactor;

// Create an array of unit conversion factors
UnitConversionFactor unit_conversion_factors[] = {
    {"kg", "g", 1000.0},
    {"L", "ml", 1000.0},
    {"km", "m", 1000.0},
    {"kmh", "mph", 1.61111},
    {"°C", "°F", (double)5.0 / 9.0 + 32.0}
};

// Function to convert units
double convert_units(double value, char *unit_from, char *unit_to) {
    int i = 0;

    // Iterate over the array of unit conversion factors
    for (i = 0; i < sizeof(unit_conversion_factors) / sizeof(UnitConversionFactor); i++) {
        // Check if the unit conversion factor matches the specified units
        if (strcmp(unit_conversion_factors[i].unit_from, unit_from) == 0 && strcmp(unit_conversion_factors[i].unit_to, unit_to) == 0) {
            // Return the converted value
            return value * unit_conversion_factors[i].conversion_factor;
        }
    }

    // Return an error if no conversion factor is found
    return -1;
}

int main() {
    double value = 10.0;
    char *unit_from = "kg";
    char *unit_to = "g";

    double converted_value = convert_units(value, unit_from, unit_to);

    if (converted_value != -1) {
        printf("%f %s is equal to %f %s.\n", value, unit_from, converted_value, unit_to);
    } else {
        printf("Error converting units.\n");
    }

    return 0;
}