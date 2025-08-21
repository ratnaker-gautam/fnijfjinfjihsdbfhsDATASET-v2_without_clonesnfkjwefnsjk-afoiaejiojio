//LLAMA2-13B DATASET v1.0 Category: Unit converter ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_UNITS 10

struct unit_type {
    const char *name;
    double conversion_factor;
};

struct unit_type units[] = {
    {"cm", 1.0},
    {"m", 100.0},
    {"km", 100000.0},
    {"mm", 0.01},
    {"ft", 3.28084},
    {"in", 0.0254},
    {"yd", 0.9144},
    {"mi", 1609.344},
    {"km", 100000.0},
    {"gal", 3.785},
    {"pt", 0.0625}
};

void init_units(void) {
    int i;
    for (i = 0; i < MAX_UNITS; i++) {
        units[i].conversion_factor = 1.0;
    }
}

double convert_unit(const char *from_unit, const char *to_unit) {
    int from_index = 0;
    int to_index = 0;

    for (int i = 0; i < MAX_UNITS; i++) {
        if (strcmp(from_unit, units[i].name) == 0) {
            from_index = i;
            break;
        }
    }

    for (int i = 0; i < MAX_UNITS; i++) {
        if (strcmp(to_unit, units[i].name) == 0) {
            to_index = i;
            break;
        }
    }

    if (from_index == -1 || to_index == -1) {
        printf("Invalid unit\n");
        return 0;
    }

    return units[from_index].conversion_factor * (double) units[to_index].conversion_factor;
}

int main(void) {
    init_units();

    double length = 5; // in inches
    double weight = 2.5; // lbs

    printf("Length in cm: %f\n", convert_unit("in", "cm") * length);
    printf("Length in m: %f\n", convert_unit("in", "m") * length);
    printf("Weight in kg: %f\n", convert_unit("lbs", "kg") * weight);
    printf("Weight in g: %f\n", convert_unit("lbs", "g") * weight);

    return 0;
}