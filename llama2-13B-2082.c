//LLAMA2-13B DATASET v1.0 Category: Unit converter ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_UNITS 10
#define MAX_CONVERTIONS 5

struct unit {
    char name[20];
    double value;
};

struct conversion {
    char from_unit[20];
    char to_unit[20];
    double factor;
};

int main() {
    // Initialize arrays for units and conversions
    struct unit units[MAX_UNITS] = {
        {"m", 1.0},
        {"cm", 0.01},
        {"mm", 0.001},
        {"km", 1000},
        {"mi", 1609.34},
        {"ft", 3.28084},
        {"in", 0.0254}
    };

    struct conversion conversions[MAX_CONVERTIONS] = {
        {"m", "cm", 10},
        {"cm", "mm", 0.1},
        {"mm", "m", 0.01},
        {"m", "km", 0.001},
        {"km", "mi", 0.621371},
        {"mi", "ft", 1609.34 / 3.28084},
        {"ft", "in", 12 / 3.28084}
    };

    // Define a function to convert between units
    double convert(struct unit from, struct unit to) {
        int i = 0;
        for (i = 0; i < MAX_CONVERTIONS; i++) {
            if (strcmp(conversions[i].from_unit, from.name) == 0 &&
                    strcmp(conversions[i].to_unit, to.name) == 0) {
                break;
            }
        }

        if (i == MAX_CONVERTIONS) {
            printf("Invalid conversion request. Please enter a valid unit pair.\n");
            return 0;
        }

        return conversions[i].factor * from.value;
    }

    // Main conversion loop
    while (1) {
        printf("Enter a unit to convert (m, cm, mm, km, mi, ft, in): ");
        char input[20];
        scanf("%19s", input);

        struct unit unit = {.name = input, .value = 1.0};

        printf("Enter a unit to convert to (m, cm, mm, km, mi, ft, in): ");
        char output[20];
        scanf("%19s", output);

        struct unit to_unit = {.name = output, .value = 1.0};

        double converted_value = convert(unit, to_unit);

        printf("Converted value: %f\n", converted_value);
    }

    return 0;
}