//Falcon-180B DATASET v1.0 Category: Unit converter ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_UNITS 100

typedef struct {
    char *name;
    double factor;
} Unit;

int num_units;
Unit units[MAX_UNITS];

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
    add_unit("meters", 1);
    add_unit("kilometers", 1000);
    add_unit("centimeters", 0.01);
    add_unit("millimeters", 0.001);
    add_unit("inches", 0.0254);
    add_unit("feet", 0.3048);
    add_unit("yards", 0.9144);
    add_unit("miles", 160934.4);

    char input[100];
    double value, result = 0;
    int i, j;

    while (1) {
        printf("Enter a value to convert: ");
        scanf("%lf", &value);

        printf("Enter the input unit: ");
        scanf("%s", input);

        for (i = 0; i < num_units; i++) {
            if (strcmp(input, units[i].name) == 0) {
                break;
            }
        }

        if (i == num_units) {
            printf("Error: Invalid input unit.\n");
            continue;
        }

        printf("Enter the output unit: ");
        scanf("%s", input);

        for (j = 0; j < num_units; j++) {
            if (strcmp(input, units[j].name) == 0) {
                result = value * units[j].factor;
                break;
            }
        }

        if (j == num_units) {
            printf("Error: Invalid output unit.\n");
            continue;
        }

        printf("%.2lf %s = %.2lf %s\n", value, input, result, input);
    }

    return 0;
}