//LLAMA2-13B DATASET v1.0 Category: Unit converter ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define UNIT_COUNT 12
#define UNIT_NAMES "length width height weight"
#define UNIT_SYMBOLS "m km ft yd lb kg"

struct unit {
    char name[10];
    char symbol[2];
    double conversion_factor;
};

int main() {
    // Initialize the unit array
    struct unit units[UNIT_COUNT] = {
        {"meter", "m", 1.0},
        {"kilometer", "km", 1000.0},
        {"foot", "ft", 0.3048},
        {"yard", "yd", 0.9144},
        {"pound", "lb", 0.453592},
        {"kilogram", "kg", 1000.0},
        {"inch", "in", 0.0254},
        {"centimeter", "cm", 0.01},
        {" millimeter", "mm", 0.001},
        {"gram", "g", 0.001},
        {"ton", "t", 1000000.0}
    };

    // Define the conversion functions
    double convert_meter_to_foot(double meters) {
        return meters * 0.3048;
    }

    double convert_foot_to_meter(double feet) {
        return feet / 0.3048;
    }

    double convert_kilogram_to_gram(double kilograms) {
        return kilograms * 0.001;
    }

    double convert_gram_to_kilogram(double grams) {
        return grams / 0.001;
    }

    // Define the main conversion loop
    for (int i = 0; i < UNIT_COUNT; i++) {
        for (int j = i + 1; j < UNIT_COUNT; j++) {
            double source_unit = units[i].conversion_factor;
            double target_unit = units[j].conversion_factor;
            double conversion_factor = source_unit / target_unit;

            printf("Converting from %s to %s: %f\n", units[i].name, units[j].name, conversion_factor);

            // Perform the conversion
            double input = 10.0;
            double output = input * conversion_factor;

            printf("Input in %s: %f\n", units[i].name, input);
            printf("Output in %s: %f\n", units[j].name, output);
        }
    }

    return 0;
}