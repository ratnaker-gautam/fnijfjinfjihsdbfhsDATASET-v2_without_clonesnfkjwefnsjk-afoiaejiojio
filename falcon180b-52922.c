//Falcon-180B DATASET v1.0 Category: Unit converter ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <ctype.h>
#include <math.h>
#include <string.h>
#include <locale.h>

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
        exit(1);
    }
    units[num_units].name = strdup(name);
    units[num_units].factor = factor;
    num_units++;
}

int main() {
    setlocale(LC_ALL, "");
    add_unit("meter", 1.0);
    add_unit("kilometer", 1000.0);
    add_unit("gram", 1.0);
    add_unit("kilogram", 1000.0);
    add_unit("liter", 1.0);
    add_unit("milliliter", 0.001);
    add_unit("second", 1.0);
    add_unit("minute", 60.0);
    add_unit("hour", 3600.0);

    char input[100];
    while (true) {
        printf("Enter a value to convert (e.g. 2.5 meters): ");
        fgets(input, sizeof(input), stdin);
        char *unit_name = strtok(input, " ");
        double value = atof(strtok(NULL, " "));
        int i;
        for (i = 0; i < num_units; i++) {
            if (strcmp(units[i].name, unit_name) == 0) {
                break;
            }
        }
        if (i == num_units) {
            printf("Invalid unit: %s\n", unit_name);
        } else {
            double result = value * units[i].factor;
            printf("%s = %.2f %s\n", input, result, units[i].name);
        }
    }
    return 0;
}