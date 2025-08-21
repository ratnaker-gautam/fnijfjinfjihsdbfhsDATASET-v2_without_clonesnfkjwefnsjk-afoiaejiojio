//Falcon-180B DATASET v1.0 Category: Unit converter ; Style: Ada Lovelace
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
        printf("Error: too many units.\n");
        return;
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
    add_unit(units, &num_units, "centimeter", 0.01);
    add_unit(units, &num_units, "millimeter", 0.001);
    add_unit(units, &num_units, "inch", 0.0254);
    add_unit(units, &num_units, "foot", 0.3048);
    add_unit(units, &num_units, "yard", 0.9144);
    add_unit(units, &num_units, "mile", 160934.4);

    char input[100];
    while (fgets(input, sizeof(input), stdin)!= NULL) {
        char *token = strtok(input, " ");
        if (token == NULL) {
            continue;
        }

        double value = strtod(token, NULL);
        char *unit_name = strtok(NULL, " ");

        int i;
        for (i = 0; i < num_units; i++) {
            if (strcmp(unit_name, units[i].name) == 0) {
                printf("%.2f %s = %.2f %s\n", value, unit_name, value * units[i].factor, units[i].name);
                break;
            }
        }

        if (i == num_units) {
            printf("Error: unknown unit '%s'.\n", unit_name);
        }
    }

    return 0;
}