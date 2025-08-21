//Gemma-7B DATASET v1.0 Category: Unit converter ; Style: sophisticated
#include <stdio.h>
#include <math.h>

typedef struct Unit {
    char name[20];
    double factor;
    double multiplier;
} Unit;

Unit units[] = {
    {"Gram", 1, 1000},
    {"Kilogram", 1000, 1000},
    {"Pound", 453.59, 2.2046},
    {"Ounces", 28.349, 3.5274},
    {"Liter", 1000, 1000},
    {"Cubic Centimeter", 1000, 1000},
    {"Cubic Meter", 1000000, 1000},
    {"Cubic Foot", 1638.7, 2.261}
};

double convert_unit(double value, char from_unit, char to_unit) {
    double factor = 1;
    int i = 0;

    for (i = 0; i < 8; i++) {
        if (strcmp(units[i].name, from_unit) == 0) {
            factor = units[i].factor;
        }
        if (strcmp(units[i].name, to_unit) == 0) {
            return value * factor * units[i].multiplier;
        }
    }

    return -1;
}

int main() {
    double value = 10;
    char from_unit = 'K';
    char to_unit = 'P';

    double converted_value = convert_unit(value, from_unit, to_unit);

    if (converted_value != -1) {
        printf("%f %s is equal to %f %s.\n", value, from_unit, converted_value, to_unit);
    } else {
        printf("Error converting units.\n");
    }

    return 0;
}