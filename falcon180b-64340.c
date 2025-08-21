//Falcon-180B DATASET v1.0 Category: Unit converter ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

#define MAX_UNITS 1000

typedef struct {
    char *name;
    double factor;
} Unit;

int num_units;
Unit units[MAX_UNITS];

void add_unit(char *name, double factor) {
    if (num_units >= MAX_UNITS) {
        printf("Error: Too many units.\n");
        exit(1);
    }
    units[num_units].name = strdup(name);
    units[num_units].factor = factor;
    num_units++;
}

int main() {
    add_unit("meter", 1.0);
    add_unit("kilometer", 1000.0);
    add_unit("centimeter", 0.01);
    add_unit("millimeter", 0.001);
    add_unit("inch", 0.0254);
    add_unit("foot", 0.3048);
    add_unit("yard", 0.9144);
    add_unit("mile", 160934.4);

    char input[100];
    while (fgets(input, sizeof(input), stdin)!= NULL) {
        char *token = strtok(input, " ");
        if (token == NULL)
            continue;

        Unit *from_unit = NULL;
        Unit *to_unit = NULL;
        double value = 0;

        for (int i = 0; i < num_units; i++) {
            if (strcmp(units[i].name, token) == 0) {
                from_unit = &units[i];
                break;
            }
        }

        if (from_unit == NULL) {
            printf("Invalid unit: %s\n", token);
            continue;
        }

        token = strtok(NULL, " ");
        if (token == NULL) {
            printf("Invalid input.\n");
            continue;
        }

        for (int i = 0; i < num_units; i++) {
            if (strcmp(units[i].name, token) == 0) {
                to_unit = &units[i];
                break;
            }
        }

        if (to_unit == NULL) {
            printf("Invalid unit: %s\n", token);
            continue;
        }

        token = strtok(NULL, " ");
        if (token == NULL) {
            printf("Invalid input.\n");
            continue;
        }

        value = atof(token);

        double result = value * from_unit->factor / to_unit->factor;
        printf("%s %s = %.2f %s\n", value, from_unit->name, result, to_unit->name);
    }

    return 0;
}