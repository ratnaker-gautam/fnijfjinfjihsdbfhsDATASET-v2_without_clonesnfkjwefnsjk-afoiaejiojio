//Falcon-180B DATASET v1.0 Category: Unit converter ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

#define MAX_UNITS 100

typedef struct {
    char *name;
    double factor;
} Unit;

void add_unit(Unit *units, int *num_units, char *name, double factor) {
    if (*num_units >= MAX_UNITS) {
        printf("Error: Maximum number of units reached.\n");
        return;
    }

    units[*num_units].name = strdup(name);
    units[*num_units].factor = factor;

    (*num_units)++;
}

Unit *get_unit(Unit *units, int num_units, char *name) {
    int i;

    for (i = 0; i < num_units; i++) {
        if (strcmp(units[i].name, name) == 0) {
            return &units[i];
        }
    }

    return NULL;
}

double convert(double value, Unit from_unit, Unit to_unit) {
    return (value * from_unit.factor) / to_unit.factor;
}

int main(int argc, char *argv[]) {
    Unit units[MAX_UNITS];
    int num_units = 0;

    add_unit(units, &num_units, "meters", 1.0);
    add_unit(units, &num_units, "feet", 3.28084);
    add_unit(units, &num_units, "inches", 39.3701);
    add_unit(units, &num_units, "yards", 1.09361);
    add_unit(units, &num_units, "miles", 0.000621371);

    char input[100];
    while (fgets(input, sizeof(input), stdin)) {
        char *token = strtok(input, " ");
        double value = strtod(token, NULL);

        Unit *from_unit = get_unit(units, num_units, token);
        if (from_unit == NULL) {
            printf("Error: Unknown unit '%s'.\n", token);
            continue;
        }

        token = strtok(NULL, " ");
        Unit *to_unit = get_unit(units, num_units, token);
        if (to_unit == NULL) {
            printf("Error: Unknown unit '%s'.\n", token);
            continue;
        }

        double result = convert(value, *from_unit, *to_unit);
        printf("%.2f %s = %.2f %s\n", value, token, result, to_unit->name);
    }

    return 0;
}