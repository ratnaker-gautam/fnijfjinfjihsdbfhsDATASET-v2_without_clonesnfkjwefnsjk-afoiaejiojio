//Falcon-180B DATASET v1.0 Category: Unit converter ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_UNITS 10
#define MAX_NAME_LEN 20
#define UNIT_INCREMENT 1
#define UNIT_DECREMENT -1

typedef struct {
    char name[MAX_NAME_LEN];
    double value;
} Unit;

Unit units[MAX_UNITS];
int num_units;

void add_unit(char* name, double value) {
    if (num_units >= MAX_UNITS) {
        printf("Error: Too many units defined.\n");
        return;
    }
    strcpy(units[num_units].name, name);
    units[num_units].value = value;
    num_units++;
}

int get_unit_index(char* name) {
    for (int i = 0; i < num_units; i++) {
        if (strcmp(units[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

double convert(double value, int from_unit, int to_unit) {
    double result = value;
    if (from_unit!= to_unit) {
        for (int i = 0; i < num_units; i++) {
            if (i == from_unit || i == to_unit) {
                continue;
            }
            result *= units[i].value;
        }
    }
    return result;
}

int main() {
    add_unit("meter", 1.0);
    add_unit("kilometer", 1000.0);
    add_unit("gram", 1.0);
    add_unit("kilogram", 1000.0);
    add_unit("liter", 1.0);
    add_unit("milliliter", 0.001);
    add_unit("second", 1.0);
    add_unit("minute", 60.0);
    add_unit("hour", 3600.0);
    add_unit("day", 86400.0);

    int choice;
    char input[MAX_NAME_LEN];
    double value;

    do {
        printf("Enter a unit to convert from: ");
        scanf("%s", input);
        int from_unit = get_unit_index(input);
        if (from_unit == -1) {
            printf("Invalid unit.\n");
            continue;
        }

        printf("Enter a unit to convert to: ");
        scanf("%s", input);
        int to_unit = get_unit_index(input);
        if (to_unit == -1) {
            printf("Invalid unit.\n");
            continue;
        }

        printf("Enter a value to convert: ");
        scanf("%lf", &value);

        double result = convert(value, from_unit, to_unit);
        printf("%.2lf %s = %.2lf %s\n", value, input, result, units[to_unit].name);

        printf("Do another conversion? (y/n): ");
        scanf(" %c", &choice);

    } while (choice == 'y' || choice == 'Y');

    return 0;
}