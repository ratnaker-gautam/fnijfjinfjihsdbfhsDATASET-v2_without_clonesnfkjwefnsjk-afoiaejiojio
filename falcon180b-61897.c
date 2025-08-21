//Falcon-180B DATASET v1.0 Category: Unit converter ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_UNITS 10
#define MAX_NAME_LEN 20

typedef struct {
    char name[MAX_NAME_LEN];
    double factor;
} unit;

void add_unit(unit *units, int *num_units, char *name, double factor) {
    if (*num_units >= MAX_UNITS) {
        printf("Error: Maximum number of units reached.\n");
        return;
    }

    strncpy(units[*num_units].name, name, MAX_NAME_LEN);
    units[*num_units].factor = factor;

    (*num_units)++;
}

void print_units(unit *units, int num_units) {
    printf("Available units:\n");
    for (int i = 0; i < num_units; i++) {
        printf("%s: %s\n", units[i].name, units[i].name);
    }
}

int main() {
    unit units[MAX_UNITS];
    int num_units = 0;

    add_unit(units, &num_units, "meters", 1.0);
    add_unit(units, &num_units, "feet", 0.3048);
    add_unit(units, &num_units, "inches", 0.0254);
    add_unit(units, &num_units, "centimeters", 0.01);

    int choice;
    double value, result;
    char unit_name[MAX_NAME_LEN];

    do {
        printf("Enter the number of the unit you want to convert from:\n");
        for (int i = 0; i < num_units; i++) {
            printf("%d. %s\n", i+1, units[i].name);
        }

        scanf("%d", &choice);

        printf("Enter the value you want to convert: ");
        scanf("%lf", &value);

        printf("Enter the unit you want to convert to:\n");
        scanf(" %[^\n]", unit_name);

        for (int i = 0; i < num_units; i++) {
            if (strcmp(unit_name, units[i].name) == 0) {
                result = value * units[i].factor;
                printf("Result: %.2lf %s = %.2lf %s\n", value, units[i].name, result, unit_name);
                break;
            }
        }

    } while (choice!= 0);

    return 0;
}