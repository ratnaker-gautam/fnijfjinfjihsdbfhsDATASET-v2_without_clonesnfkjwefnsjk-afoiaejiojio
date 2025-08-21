//Falcon-180B DATASET v1.0 Category: Unit converter ; Style: happy
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_UNITS 10

typedef struct {
    char *name;
    double factor;
} Unit;

void print_units(Unit units[], int num_units) {
    printf("Available units:\n");
    for (int i = 0; i < num_units; i++) {
        printf("%s (%c)\n", units[i].name, toupper(units[i].name[0]));
    }
}

int get_unit_index(Unit units[], int num_units, char *input) {
    for (int i = 0; i < num_units; i++) {
        if (strcmp(units[i].name, input) == 0) {
            return i;
        }
    }
    return -1;
}

double convert(double value, Unit from, Unit to) {
    return value * from.factor / to.factor;
}

int main() {
    Unit units[] = {
        {"meters", 1.0},
        {"feet", 3.28084},
        {"yards", 1.09361},
        {"miles", 0.000621371},
        {"kilograms", 1.0},
        {"pounds", 2.20462},
        {"ounces", 35.274},
        {"gallons", 3.78541},
        {"liters", 1.0},
        {"celsius", 1.0}
    };

    int num_units = sizeof(units) / sizeof(Unit);

    print_units(units, num_units);

    char input[100];
    while (1) {
        printf("Enter a value to convert: ");
        scanf("%s", input);

        double value = atof(input);

        printf("Enter the unit of the value: ");
        scanf("%s", input);

        int from_index = get_unit_index(units, num_units, input);
        if (from_index == -1) {
            printf("Invalid unit.\n");
            continue;
        }

        printf("Enter the unit to convert to: ");
        scanf("%s", input);

        int to_index = get_unit_index(units, num_units, input);
        if (to_index == -1) {
            printf("Invalid unit.\n");
            continue;
        }

        double result = convert(value, units[from_index], units[to_index]);

        printf("%.2f %s = %.2f %s\n", value, units[from_index].name, result, units[to_index].name);
    }

    return 0;
}