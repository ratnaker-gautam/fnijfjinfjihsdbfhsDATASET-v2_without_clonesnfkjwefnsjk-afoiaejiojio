//Falcon-180B DATASET v1.0 Category: Unit converter ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_UNITS 10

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

void print_units() {
    printf("Available units:\n");
    for (int i = 0; i < num_units; i++) {
        printf("%s (%g)\n", units[i].name, units[i].factor);
    }
}

int main() {
    add_unit("meter", 1.0);
    add_unit("kilometer", 1000.0);
    add_unit("inch", 0.0254);
    add_unit("foot", 0.3048);
    add_unit("yard", 0.9144);
    add_unit("mile", 160934.4);
    add_unit("liter", 1.0);
    add_unit("gallon", 3.78541);
    add_unit("ounce", 0.0283495);
    add_unit("pound", 0.453592);

    print_units();

    char input[100];
    while (1) {
        printf("Enter a value and the units to convert from and to:\n");
        scanf("%s", input);
        char *from_unit = strtok(input, " ");
        char *to_unit = strtok(NULL, " ");
        double value = strtod(from_unit, NULL);

        if (value == 0) {
            printf("Error: Value cannot be zero.\n");
            continue;
        }

        struct unit *from_u = NULL;
        struct unit *to_u = NULL;
        for (int i = 0; i < num_units; i++) {
            if (strcmp(from_unit, units[i].name) == 0) {
                from_u = &units[i];
            }
            if (strcmp(to_unit, units[i].name) == 0) {
                to_u = &units[i];
            }
        }

        if (from_u == NULL || to_u == NULL) {
            printf("Error: Invalid units specified.\n");
            continue;
        }

        double result = value * from_u->factor / to_u->factor;
        printf("%s %s is %g %s.\n", value, from_unit, result, to_unit);
    }

    return 0;
}