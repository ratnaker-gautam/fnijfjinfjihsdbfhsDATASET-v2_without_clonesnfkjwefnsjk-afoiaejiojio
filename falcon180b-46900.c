//Falcon-180B DATASET v1.0 Category: Unit converter ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_UNITS 10

typedef struct {
    char *name;
    double factor;
} Unit;

void add_unit(Unit *units, int *num_units, char *name, double factor) {
    if (*num_units >= MAX_UNITS) {
        printf("Error: Maximum number of units reached.\n");
        exit(1);
    }

    units[*num_units].name = strdup(name);
    units[*num_units].factor = factor;

    (*num_units)++;
}

int main() {
    Unit units[MAX_UNITS];
    int num_units = 0;

    add_unit(units, &num_units, "meter", 1.0);
    add_unit(units, &num_units, "kilometer", 1000.0);
    add_unit(units, &num_units, "inch", 0.0254);
    add_unit(units, &num_units, "foot", 0.3048);
    add_unit(units, &num_units, "yard", 0.9144);
    add_unit(units, &num_units, "mile", 160934.4);

    char input[100];
    while (1) {
        printf("Enter a value to convert: ");
        scanf("%s", input);

        int i;
        for (i = 0; i < num_units; i++) {
            if (strcmp(input, units[i].name) == 0) {
                break;
            }
        }

        if (i == num_units) {
            printf("Error: Invalid unit.\n");
            continue;
        }

        double value = atof(input);
        int j;
        for (j = 0; j < num_units; j++) {
            if (j == i) {
                continue;
            }

            double result = value * units[j].factor;
            printf("%s = %.2f %s\n", input, result, units[j].name);
        }
    }

    return 0;
}