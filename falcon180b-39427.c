//Falcon-180B DATASET v1.0 Category: Unit converter ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

#define MAX_UNITS 100

struct unit {
    char *name;
    double factor;
};

struct unit units[MAX_UNITS];
int num_units;

void add_unit(char *name, double factor) {
    if (num_units >= MAX_UNITS) {
        printf("Error: Too many units defined.\n");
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
    add_unit("nautical mile", 1852.0);
    add_unit("light year", 9.461e15);

    char input[100];
    while (1) {
        printf("Enter a value to convert:\n");
        scanf("%s", input);
        int i;
        for (i = 0; i < num_units; i++) {
            if (strcmp(input, units[i].name) == 0) {
                printf("1 %s = %.2f %s\n", units[i].name, 1.0, units[i].name);
                break;
            }
        }
        if (i == num_units) {
            printf("Invalid unit.\n");
        }
        printf("Enter the unit to convert to:\n");
        scanf("%s", input);
        for (i = 0; i < num_units; i++) {
            if (strcmp(input, units[i].name) == 0) {
                printf("%.2f %s = %.2f %s\n", 1.0, units[i].name, 1.0 / units[i].factor, input);
                break;
            }
        }
        if (i == num_units) {
            printf("Invalid unit.\n");
        }
    }

    return 0;
}