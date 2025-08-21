//LLAMA2-13B DATASET v1.0 Category: Unit converter ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_UNITS 10

typedef struct {
    char name[20];
    double factor;
} Unit;

 Unit units[MAX_UNITS] = {
    {"inch", 2.54},
    {"foot", 12},
    {"yard", 36},
    {"mile", 5280},
    {"centimeter", 0.01},
    {"meter", 100},
    {"kilometer", 100000},
    {"gram", 0.001},
    {"kilogram", 1000},
    {"pound", 453.592}
};

void init_units(void);
double convert_unit(char *from_unit, char *to_unit, double value);

int main() {
    init_units();

    double height = 175; // inch
    double weight = 60; // kilogram

    printf("Height in different units:\n");
    printf("Inch: %f\n", height);
    printf("Foot: %f\n", convert_unit("inch", "foot", height));
    printf("Yard: %f\n", convert_unit("inch", "yard", height));
    printf("Mile: %f\n", convert_unit("inch", "mile", height));

    printf("Weight in different units:\n");
    printf("Kilogram: %f\n", weight);
    printf("Gram: %f\n", convert_unit("kilogram", "gram", weight));
    printf("Pound: %f\n", convert_unit("kilogram", "pound", weight));

    return 0;
}

void init_units(void) {
    int i;

    for (i = 0; i < MAX_UNITS; i++) {
        units[i].factor = 1;
    }
}

double convert_unit(char *from_unit, char *to_unit, double value) {
    int i = 0;

    for (i = 0; i < MAX_UNITS; i++) {
        if (strcmp(units[i].name, from_unit) == 0) {
            break;
        }
    }

    if (i == MAX_UNITS) {
        printf("Invalid unit: %s\n", from_unit);
        return -1;
    }

    value *= units[i].factor;

    i = 0;

    for (i = 0; i < MAX_UNITS; i++) {
        if (strcmp(units[i].name, to_unit) == 0) {
            break;
        }
    }

    if (i == MAX_UNITS) {
        printf("Invalid unit: %s\n", to_unit);
        return -1;
    }

    value /= units[i].factor;

    return value;
}