//Falcon-180B DATASET v1.0 Category: Unit converter ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_UNITS 20

typedef struct {
    char *name;
    double factor;
} Unit;

void add_unit(Unit *units, int *num_units, char *name, double factor) {
    if (*num_units >= MAX_UNITS) {
        printf("Error: Too many units defined.\n");
        exit(1);
    }

    units[*num_units].name = strdup(name);
    units[*num_units].factor = factor;

    (*num_units)++;
}

int main() {
    Unit units[MAX_UNITS];
    int num_units = 0;

    add_unit(units, &num_units, "inches", 0.393701);
    add_unit(units, &num_units, "feet", 3.28084);
    add_unit(units, &num_units, "yards", 1.09361);
    add_unit(units, &num_units, "miles", 0.000621371);

    add_unit(units, &num_units, "millimeters", 25.4);
    add_unit(units, &num_units, "centimeters", 2.54);
    add_unit(units, &num_units, "meters", 1);
    add_unit(units, &num_units, "kilometers", 0.001);

    int choice;
    double value, result = 0;
    char input[100];

    do {
        printf("Enter the unit you want to convert from:\n");
        for (int i = 0; i < num_units; i++) {
            printf("%d. %s\n", i+1, units[i].name);
        }

        scanf("%d", &choice);

        printf("Enter the value you want to convert:\n");
        scanf("%lf", &value);

        printf("Enter the unit you want to convert to:\n");
        scanf("%s", input);

        for (int i = 0; i < num_units; i++) {
            if (strcmp(input, units[i].name) == 0) {
                result = value * units[i].factor;
                break;
            }
        }

        if (result == 0) {
            printf("Error: Invalid unit.\n");
        } else {
            printf("%.2lf %s = %.2lf %s\n", value, units[choice-1].name, result, input);
        }

        printf("Do you want to convert another value? (y/n): ");
        scanf(" %c", &input[0]);
    } while (input[0] == 'y' || input[0] == 'Y');

    return 0;
}