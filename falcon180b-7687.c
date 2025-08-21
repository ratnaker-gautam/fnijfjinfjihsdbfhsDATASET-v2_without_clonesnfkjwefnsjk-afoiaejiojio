//Falcon-180B DATASET v1.0 Category: Unit converter ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_UNITS 10

typedef struct {
    char *name;
    float factor;
} unit;

unit units[MAX_UNITS];
int num_units;

void add_unit(char *name, float factor) {
    if (num_units >= MAX_UNITS) {
        printf("Error: maximum number of units reached.\n");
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
        printf("Enter a value to convert:\n");
        scanf("%s", input);
        int i;
        for (i = 0; i < num_units; i++) {
            if (strcmp(input, units[i].name) == 0) {
                printf("Value is already in %s.\n", units[i].name);
                break;
            }
        }
        if (i == num_units) {
            printf("Invalid unit.\n");
            continue;
        }
        int target_unit;
        printf("Enter target unit:\n");
        scanf("%s", input);
        for (target_unit = 0; target_unit < num_units; target_unit++) {
            if (strcmp(input, units[target_unit].name) == 0) {
                break;
            }
        }
        if (target_unit == num_units) {
            printf("Invalid target unit.\n");
            continue;
        }
        float result = (float)atof(input) * units[i].factor / units[target_unit].factor;
        printf("%.2f %s = %.2f %s\n", atof(input), units[i].name, result, units[target_unit].name);
    }

    return 0;
}