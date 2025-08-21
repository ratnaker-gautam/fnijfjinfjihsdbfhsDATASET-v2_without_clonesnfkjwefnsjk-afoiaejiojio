//Falcon-180B DATASET v1.0 Category: Unit converter ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_UNITS 10

typedef struct {
    char *name;
    double factor;
} Unit;

Unit units[MAX_UNITS];
int num_units;

void add_unit(char *name, double factor) {
    if (num_units >= MAX_UNITS) {
        printf("Error: Too many units!\n");
        return;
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
    while (1) {
        printf("Enter a value and its unit (e.g. 10 meter): ");
        scanf("%s", input);

        char *value_str = strtok(input, " ");
        char *unit_str = strtok(NULL, " ");

        if (value_str == NULL || unit_str == NULL) {
            printf("Invalid input!\n");
            continue;
        }

        double value = atof(value_str);
        int unit_index = -1;

        for (int i = 0; i < num_units; i++) {
            if (strcmp(unit_str, units[i].name) == 0) {
                unit_index = i;
                break;
            }
        }

        if (unit_index == -1) {
            printf("Invalid unit!\n");
            continue;
        }

        double result = value * units[unit_index].factor;

        printf("%.2f %s = %.2f %s\n", value, unit_str, result, units[unit_index].name);
    }

    return 0;
}