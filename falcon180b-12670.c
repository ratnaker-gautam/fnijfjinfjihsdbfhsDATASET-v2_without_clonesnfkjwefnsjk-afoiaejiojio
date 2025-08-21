//Falcon-180B DATASET v1.0 Category: Unit converter ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_UNITS 100

typedef struct {
    char *name;
    double factor;
} Unit;

Unit units[MAX_UNITS];
int num_units;

void add_unit(char *name, double factor) {
    if (num_units >= MAX_UNITS) {
        printf("Error: Too many units defined.\n");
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
    while (1) {
        printf("Enter a value and units to convert (e.g. 10 meter): ");
        scanf("%s", input);
        char *value_str = strtok(input, " ");
        double value = atof(value_str);
        char *unit_str = strtok(NULL, " ");

        int found_unit = 0;
        for (int i = 0; i < num_units; i++) {
            if (strcmp(unit_str, units[i].name) == 0) {
                printf("%.2f %s = %.2f %s\n", value, unit_str, value * units[i].factor, units[i].name);
                found_unit = 1;
                break;
            }
        }

        if (!found_unit) {
            printf("Error: Unknown unit '%s'.\n", unit_str);
        }
    }

    return 0;
}