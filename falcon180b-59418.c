//Falcon-180B DATASET v1.0 Category: Unit converter ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_UNITS 10

typedef struct {
    char *name;
    double factor;
} unit;

unit units[MAX_UNITS];
int num_units;

void add_unit(char *name, double factor) {
    if (num_units >= MAX_UNITS) {
        printf("Error: maximum number of units reached.\n");
        return;
    }
    units[num_units].name = strdup(name);
    units[num_units].factor = factor;
    num_units++;
}

int main() {
    add_unit("meter", 1);
    add_unit("kilometer", 1000);
    add_unit("centimeter", 0.01);
    add_unit("millimeter", 0.001);
    add_unit("inch", 0.0254);
    add_unit("foot", 0.3048);
    add_unit("yard", 0.9144);
    add_unit("mile", 160934.4);
    add_unit("nautical mile", 1852);

    char *input;
    double value, result;
    int i, choice;

    printf("Enter a value to convert:\n");
    scanf("%lf", &value);

    printf("Enter the input unit:\n");
    scanf("%s", input);

    printf("Enter the output unit:\n");
    scanf("%s", input);

    for (i = 0; i < num_units; i++) {
        if (strcmp(input, units[i].name) == 0) {
            break;
        }
    }
    if (i == num_units) {
        printf("Invalid input unit.\n");
        return 1;
    }

    for (i = 0; i < num_units; i++) {
        if (strcmp(input, units[i].name) == 0) {
            break;
        }
    }
    if (i == num_units) {
        printf("Invalid output unit.\n");
        return 1;
    }

    result = value * units[i].factor;

    printf("%.2lf %s = %.2lf %s\n", value, input, result, units[i].name);

    return 0;
}