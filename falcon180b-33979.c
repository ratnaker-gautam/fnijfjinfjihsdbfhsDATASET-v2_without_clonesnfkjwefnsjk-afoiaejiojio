//Falcon-180B DATASET v1.0 Category: Unit converter ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_UNITS 10

struct Unit {
    char *name;
    double factor;
};

struct Unit units[MAX_UNITS];

int main() {
    int num_units;
    char unit_name[20];

    printf("Welcome to the Unit Converter!\n");
    printf("Enter the number of units you want to convert: ");
    scanf("%d", &num_units);

    if (num_units > MAX_UNITS) {
        printf("Error: Maximum number of units is %d\n", MAX_UNITS);
        return 1;
    }

    printf("Enter the name of the first unit: ");
    scanf("%s", unit_name);
    strcpy(units[0].name, unit_name);

    printf("Enter the conversion factor for %s: ", units[0].name);
    scanf("%lf", &units[0].factor);

    for (int i = 1; i < num_units; i++) {
        printf("Enter the name of the %dth unit: ", i + 1);
        scanf("%s", unit_name);
        strcpy(units[i].name, unit_name);

        printf("Enter the conversion factor for %s: ", units[i].name);
        scanf("%lf", &units[i].factor);
    }

    printf("Enter the value you want to convert: ");
    double value;
    scanf("%lf", &value);

    printf("Enter the unit you want to convert from: ");
    char from_unit[20];
    scanf("%s", from_unit);

    int from_unit_index = -1;
    for (int i = 0; i < num_units; i++) {
        if (strcmp(from_unit, units[i].name) == 0) {
            from_unit_index = i;
            break;
        }
    }

    if (from_unit_index == -1) {
        printf("Error: Invalid unit %s\n", from_unit);
        return 1;
    }

    int to_unit_index;
    printf("Enter the unit you want to convert to: ");
    scanf("%d", &to_unit_index);

    if (to_unit_index < 0 || to_unit_index >= num_units) {
        printf("Error: Invalid unit index %d\n", to_unit_index);
        return 1;
    }

    double result = value * units[to_unit_index].factor / units[from_unit_index].factor;

    printf("%.2lf %s = %.2lf %s\n", value, from_unit, result, units[to_unit_index].name);

    return 0;
}