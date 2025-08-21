//Falcon-180B DATASET v1.0 Category: Unit converter ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

#define MAX_UNITS 10

struct unit_conversion {
    char name[30];
    double factor;
    char symbol[10];
};

void add_unit(struct unit_conversion units[], char name[], double factor, char symbol[]) {
    int i;
    for (i = 0; i < MAX_UNITS; i++) {
        if (units[i].name[0] == '\0') {
            strcpy(units[i].name, name);
            units[i].factor = factor;
            strcpy(units[i].symbol, symbol);
            return;
        }
    }
    printf("Error: Maximum number of units reached.\n");
    exit(1);
}

int main() {
    struct unit_conversion units[MAX_UNITS];
    int num_units = 0;

    add_unit(units, "Meters", 1.0, "m");
    add_unit(units, "Kilometers", 1000.0, "km");
    add_unit(units, "Centimeters", 0.01, "cm");

    while (1) {
        printf("\nUnit Converter\n");
        printf("-----------------\n");
        printf("Enter a value: ");
        double value;
        scanf("%lf", &value);

        printf("Enter the unit of the value: ");
        char unit[30];
        scanf("%s", unit);

        int i;
        for (i = 0; i < num_units; i++) {
            if (strcmp(unit, units[i].symbol) == 0) {
                break;
            }
        }

        if (i == num_units) {
            printf("Error: Invalid unit.\n");
        } else {
            double result = value * units[i].factor;
            printf("Result: %.2lf %s = %.2lf %s\n", value, unit, result, units[i].name);
        }

        printf("\nDo you want to continue? (y/n): ");
        char cont;
        scanf("%s", &cont);
        if (strcmp(cont, "n") == 0) {
            break;
        }
    }

    return 0;
}