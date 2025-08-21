//Falcon-180B DATASET v1.0 Category: Unit converter ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_UNITS 10
#define MAX_CONVERSIONS 100

typedef struct {
    char *name;
    double factor;
} Unit;

Unit units[MAX_UNITS];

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

int get_unit_index(char *name) {
    for (int i = 0; i < num_units; i++) {
        if (strcmp(units[i].name, name) == 0) {
            return i;
        }
    }

    return -1;
}

void convert(double value, char *from_unit, char *to_unit) {
    int from_index = get_unit_index(from_unit);
    int to_index = get_unit_index(to_unit);

    if (from_index == -1 || to_index == -1) {
        printf("Error: Invalid unit.\n");
        exit(1);
    }

    double result = value * units[from_index].factor / units[to_index].factor;

    printf("%.2f %s = %.2f %s\n", value, from_unit, result, to_unit);
}

int main() {
    add_unit("meter", 1.0);
    add_unit("kilometer", 1000.0);
    add_unit("gram", 1.0);
    add_unit("kilogram", 1000.0);

    int num_conversions;

    printf("Enter the number of conversions you want to perform: ");
    scanf("%d", &num_conversions);

    for (int i = 0; i < num_conversions; i++) {
        char from_unit[20], to_unit[20];

        printf("Enter the unit you want to convert from: ");
        scanf("%s", from_unit);

        printf("Enter the unit you want to convert to: ");
        scanf("%s", to_unit);

        double value;

        printf("Enter the value you want to convert: ");
        scanf("%lf", &value);

        convert(value, from_unit, to_unit);
    }

    return 0;
}