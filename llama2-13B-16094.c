//LLAMA2-13B DATASET v1.0 Category: Unit converter ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_UNITS 10

struct unit {
    char name[20];
    double conversion_factor;
};

struct unit units[MAX_UNITS] = {
    {"meter", 1.0},
    {"kilometer", 1000.0},
    {"centimeter", 0.01},
    {" millimeter", 0.001},
    {"yard", 0.9144},
    {"foot", 0.3048},
    {"inch", 0.0254},
    {"pound", 0.453592},
    {"ounce", 0.0283495},
    {"gram", 0.001}
};

void init_units(void);
void convert_units(double value, char *from_unit, char *to_unit);

int main() {
    init_units();

    double value = 10.25;
    char from_unit[] = "meter";
    char to_unit[] = "foot";

    convert_units(value, from_unit, to_unit);

    printf("The value in %s is %f\n", to_unit, value);

    return 0;
}

void init_units(void) {
    for (int i = 0; i < MAX_UNITS; i++) {
        units[i].conversion_factor = 1.0;
    }
}

void convert_units(double value, char *from_unit, char *to_unit) {
    for (int i = 0; i < MAX_UNITS; i++) {
        if (strcmp(from_unit, units[i].name) == 0) {
            value *= units[i].conversion_factor;
            break;
        }
    }

    for (int i = 0; i < MAX_UNITS; i++) {
        if (strcmp(to_unit, units[i].name) == 0) {
            value /= units[i].conversion_factor;
            break;
        }
    }
}