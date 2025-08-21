//Falcon-180B DATASET v1.0 Category: Unit converter ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_UNITS 100

struct unit_conversion {
    char *name;
    double factor;
};

struct unit_conversion units[MAX_UNITS];
int num_units = 0;

void add_unit(char *name, double factor) {
    if (num_units >= MAX_UNITS) {
        printf("Error: Maximum number of units reached.\n");
        return;
    }
    units[num_units].name = strdup(name);
    units[num_units].factor = factor;
    num_units++;
}

int main() {
    add_unit("meters", 1.0);
    add_unit("centimeters", 0.01);
    add_unit("kilometers", 1000.0);
    add_unit("inches", 0.0254);
    add_unit("feet", 0.3048);
    add_unit("yards", 0.9144);
    add_unit("miles", 160934.4);

    char input[100];
    while (1) {
        printf("Enter a value to convert:\n");
        scanf("%s", input);
        int i;
        for (i = 0; i < num_units; i++) {
            if (strcmp(input, units[i].name) == 0) {
                printf("Value already in %s.\n", units[i].name);
                break;
            }
        }
        if (i == num_units) {
            printf("Invalid unit.\n");
        }
    }

    return 0;
}