//LLAMA2-13B DATASET v1.0 Category: Unit converter ; Style: detailed
#include <stdio.h>
#include <string.h>

#define MAX_UNITS 10
#define MAX_CONVERTIONS 5

// Structure to hold unit information
typedef struct {
    char name[50];    // Unit name
    double factor;    // Conversion factor
} unit_t;

// Array to hold unit information
unit_t units[MAX_UNITS] = {
    {"feet", 0.3048},
    {"inches", 0.0254},
    {"yards", 0.9144},
    {"meters", 1.0},
    {"kilometers", 1.609344},
    {"grams", 0.001},
    {"ounces", 0.0283168},
    {"pounds", 0.453592},
    {"tonnes", 1000.0}
};

// Function to convert a unit
double convert_unit(unit_t *unit, double value) {
    // Check if the input value is negative
    if (value < 0) {
        value = -value;
    }

    // Find the corresponding conversion factor
    for (int i = 0; i < MAX_CONVERTIONS; i++) {
        if (strcmp(units[i].name, unit->name) == 0) {
            return value * units[i].factor;
        }
    }

    // If no matching conversion factor is found, return the original value
    return value;
}

int main() {
    // Define input and output values
    double input_value = 5.0;
    double output_value = 0.0;

    // Choose the input unit
    unit_t input_unit = {"feet", 0.3048};

    // Choose the output unit
    unit_t output_unit = {"meters", 1.0};

    // Convert the input value to the output unit
    output_value = convert_unit(&input_unit, input_value);

    // Print the output value and unit
    printf("The value of %s is %f %s\n", input_unit.name, output_value, output_unit.name);

    return 0;
}