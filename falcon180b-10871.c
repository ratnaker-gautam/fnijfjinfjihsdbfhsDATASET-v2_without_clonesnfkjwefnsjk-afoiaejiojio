//Falcon-180B DATASET v1.0 Category: Unit converter ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_UNITS 5

typedef struct {
    char *name;
    double conversion_factor;
} unit;

unit units[MAX_UNITS];
int num_units;

void add_unit(char *name, double conversion_factor) {
    if (num_units >= MAX_UNITS) {
        printf("Error: Maximum number of units reached.\n");
        exit(1);
    }
    units[num_units].name = strdup(name);
    units[num_units].conversion_factor = conversion_factor;
    num_units++;
}

void convert(double value, char *from_unit, char *to_unit) {
    int i;
    for (i = 0; i < num_units; i++) {
        if (strcmp(units[i].name, from_unit) == 0) {
            printf("%f %s = %f %s\n", value, from_unit, value * units[i].conversion_factor, to_unit);
            return;
        }
    }
    printf("Error: Invalid unit.\n");
}

int main() {
    add_unit("meter", 1.0);
    add_unit("kilometer", 1000.0);
    add_unit("gram", 1.0);
    add_unit("kilogram", 1000.0);
    add_unit("liter", 1.0);

    while (1) {
        printf("Enter the value to convert: ");
        double value;
        scanf("%lf", &value);

        printf("Enter the unit to convert from: ");
        char from_unit[20];
        scanf("%s", from_unit);

        printf("Enter the unit to convert to: ");
        char to_unit[20];
        scanf("%s", to_unit);

        convert(value, from_unit, to_unit);
    }

    return 0;
}