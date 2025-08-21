//Falcon-180B DATASET v1.0 Category: Unit converter ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_UNITS 100
#define MAX_CONVERSIONS 1000

typedef struct {
    char *name;
    double factor;
} Unit;

typedef struct {
    char *from_unit;
    char *to_unit;
    double factor;
} Conversion;

int num_units = 0;
Unit units[MAX_UNITS];
int num_conversions = 0;
Conversion conversions[MAX_CONVERSIONS];

void add_unit(char *name, double factor) {
    if (num_units >= MAX_UNITS) {
        printf("Error: Too many units.\n");
        return;
    }
    units[num_units].name = strdup(name);
    units[num_units].factor = factor;
    num_units++;
}

void add_conversion(char *from_unit, char *to_unit, double factor) {
    if (num_conversions >= MAX_CONVERSIONS) {
        printf("Error: Too many conversions.\n");
        return;
    }
    for (int i = 0; i < num_units; i++) {
        if (strcmp(units[i].name, from_unit) == 0) {
            conversions[num_conversions].from_unit = strdup(from_unit);
            conversions[num_conversions].to_unit = strdup(to_unit);
            conversions[num_conversions].factor = factor;
            num_conversions++;
            return;
        }
    }
    printf("Error: Unit not found.\n");
}

double convert(char *from_unit, char *to_unit, double value) {
    for (int i = 0; i < num_conversions; i++) {
        if (strcmp(conversions[i].from_unit, from_unit) == 0 && strcmp(conversions[i].to_unit, to_unit) == 0) {
            return value * conversions[i].factor;
        }
    }
    printf("Error: Conversion not found.\n");
    return 0;
}

int main() {
    add_unit("meter", 1.0);
    add_unit("kilometer", 1000.0);
    add_unit("gram", 1.0);
    add_unit("kilogram", 1000.0);
    add_conversion("meter", "kilometer", 0.001);
    add_conversion("gram", "kilogram", 0.001);

    double distance = convert("meter", "kilometer", 5000.0);
    printf("5000 meters is %g kilometers.\n", distance);

    double weight = convert("gram", "kilogram", 2000.0);
    printf("2000 grams is %g kilograms.\n", weight);

    return 0;
}