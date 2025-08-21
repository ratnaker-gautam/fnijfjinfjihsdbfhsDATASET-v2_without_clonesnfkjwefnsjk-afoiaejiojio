//Falcon-180B DATASET v1.0 Category: Unit converter ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_UNITS 100

typedef struct {
    char *name;
    double factor;
} unit;

unit units[MAX_UNITS];
int num_units;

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
    add_unit("meter", 1.0);
    add_unit("centimeter", 0.01);
    add_unit("millimeter", 0.001);
    add_unit("kilometer", 1000.0);
    add_unit("inch", 0.0254);
    add_unit("foot", 0.3048);
    add_unit("yard", 0.9144);
    add_unit("mile", 160934.4);

    char input[100];
    while (1) {
        printf("Enter a value to convert: ");
        scanf("%s", input);

        int i;
        for (i = 0; i < num_units; i++) {
            if (strcmp(input, units[i].name) == 0) {
                printf("Value = 1\n");
                break;
            }
        }

        if (i == num_units) {
            printf("Error: Invalid unit.\n");
        }

        printf("Convert to: ");
        scanf("%s", input);

        i = 0;
        while (i < num_units && strcmp(input, units[i].name)!= 0) {
            i++;
        }

        if (i == num_units) {
            printf("Error: Invalid unit.\n");
        } else {
            double result = (double)atoi(input) * units[i].factor;
            printf("Result = %.2f\n", result);
        }
    }

    return 0;
}