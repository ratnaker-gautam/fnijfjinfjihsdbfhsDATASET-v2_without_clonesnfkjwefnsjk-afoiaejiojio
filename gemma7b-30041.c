//Gemma-7B DATASET v1.0 Category: Unit converter ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

typedef struct UnitConverter {
    char unit_from[20];
    char unit_to[20];
    double conversion_factor;
    double conversion_constant;
} UnitConverter;

UnitConverter unit_converter_table[] = {
    {"kg", "g", 1000, 0},
    {"L", "ml", 1000, 0},
    {"km", "m", 1000, 0},
    {"kmh", "mph", 1.611, 0},
    {"V", "mv", 1000, 0}
};

double convert_units(char *unit_from, char *unit_to, double value) {
    int i = 0;
    double conversion_factor = 0;
    double conversion_constant = 0;

    for (i = 0; i < sizeof(unit_converter_table) / sizeof(UnitConverter); i++) {
        if (strcmp(unit_converter_table[i].unit_from, unit_from) == 0 && strcmp(unit_converter_table[i].unit_to, unit_to) == 0) {
            conversion_factor = unit_converter_table[i].conversion_factor;
            conversion_constant = unit_converter_table[i].conversion_constant;
        }
    }

    if (conversion_factor == 0) {
        return -1;
    }

    return value * conversion_factor + conversion_constant;
}

int main() {
    double value = 10;
    char *unit_from = "kg";
    char *unit_to = "g";

    double converted_value = convert_units(unit_from, unit_to, value);

    if (converted_value != -1) {
        printf("%lf %s is equal to %lf %s\n", value, unit_from, converted_value, unit_to);
    } else {
        printf("Error: Unit conversion not found.\n");
    }

    return 0;
}