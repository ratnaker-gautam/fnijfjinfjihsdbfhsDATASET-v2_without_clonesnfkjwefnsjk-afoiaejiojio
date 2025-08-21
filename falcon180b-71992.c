//Falcon-180B DATASET v1.0 Category: Unit converter ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_UNITS 10

typedef struct {
    char *name;
    double factor;
} unit;

void add_unit(unit *units, int *num_units, char *name, double factor) {
    if (*num_units >= MAX_UNITS) {
        printf("Error: Maximum number of units reached.\n");
        return;
    }

    units[*num_units].name = strdup(name);
    units[*num_units].factor = factor;
    (*num_units)++;
}

int main() {
    unit units[MAX_UNITS];
    int num_units = 0;

    add_unit(units, &num_units, "meter", 1.0);
    add_unit(units, &num_units, "kilometer", 1000.0);
    add_unit(units, &num_units, "centimeter", 0.01);
    add_unit(units, &num_units, "millimeter", 0.001);
    add_unit(units, &num_units, "inch", 0.0254);
    add_unit(units, &num_units, "foot", 0.3048);
    add_unit(units, &num_units, "yard", 0.9144);
    add_unit(units, &num_units, "mile", 160934.4);

    char input[100];
    while (1) {
        printf("Enter a value to convert:\n");
        scanf("%s", input);

        double value = strtod(input, NULL);
        int from_unit = 0;
        int to_unit = 0;

        printf("Enter the unit of the value (0-%d): ", num_units - 1);
        scanf("%d", &from_unit);

        printf("Enter the unit to convert to (0-%d): ", num_units - 1);
        scanf("%d", &to_unit);

        if (from_unit == to_unit) {
            printf("Value is already in the desired unit.\n");
        } else {
            for (int i = 0; i < num_units; i++) {
                if (i == from_unit) {
                    value /= units[i].factor;
                } else if (i == to_unit) {
                    printf("%.2f %s = %.2f %s\n", value, units[i].name, value * units[i].factor, units[to_unit].name);
                    break;
                }
            }
        }
    }

    return 0;
}