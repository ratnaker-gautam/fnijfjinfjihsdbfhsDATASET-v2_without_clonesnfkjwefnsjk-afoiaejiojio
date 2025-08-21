//Falcon-180B DATASET v1.0 Category: Unit converter ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_UNITS 10
#define MAX_CONVERSIONS 100

typedef struct {
    char *name;
    double factor;
} Unit;

typedef struct {
    char *from_unit;
    char *to_unit;
    double value;
} Conversion;

Unit units[MAX_UNITS];
Conversion conversions[MAX_CONVERSIONS];
int num_units, num_conversions;

void add_unit(char *name, double factor) {
    if (num_units >= MAX_UNITS) {
        printf("Error: Too many units defined.\n");
        exit(1);
    }
    units[num_units].name = strdup(name);
    units[num_units].factor = factor;
    num_units++;
}

void add_conversion(char *from_unit, char *to_unit, double value) {
    if (num_conversions >= MAX_CONVERSIONS) {
        printf("Error: Too many conversions defined.\n");
        exit(1);
    }
    int from_index = -1, to_index = -1;
    for (int i = 0; i < num_units; i++) {
        if (strcmp(units[i].name, from_unit) == 0) {
            from_index = i;
            break;
        }
    }
    if (from_index == -1) {
        printf("Error: Unit '%s' not found.\n", from_unit);
        exit(1);
    }
    for (int i = 0; i < num_units; i++) {
        if (strcmp(units[i].name, to_unit) == 0) {
            to_index = i;
            break;
        }
    }
    if (to_index == -1) {
        printf("Error: Unit '%s' not found.\n", to_unit);
        exit(1);
    }
    conversions[num_conversions].from_unit = strdup(from_unit);
    conversions[num_conversions].to_unit = strdup(to_unit);
    conversions[num_conversions].value = value;
    num_conversions++;
}

int main() {
    add_unit("meter", 1.0);
    add_unit("kilometer", 1000.0);
    add_unit("gram", 1.0);
    add_unit("kilogram", 1000.0);
    add_conversion("meter", "kilometer", 0.001);
    add_conversion("kilogram", "gram", 1000.0);
    int choice;
    while (1) {
        printf("1. Convert units\n");
        printf("2. Exit\n");
        scanf("%d", &choice);
        if (choice == 1) {
            char from_unit[100], to_unit[100];
            double value;
            printf("Enter the unit to convert from: ");
            scanf("%s", from_unit);
            printf("Enter the unit to convert to: ");
            scanf("%s", to_unit);
            printf("Enter the value to convert: ");
            scanf("%lf", &value);
            int i;
            for (i = 0; i < num_conversions; i++) {
                if (strcmp(conversions[i].from_unit, from_unit) == 0 && strcmp(conversions[i].to_unit, to_unit) == 0) {
                    printf("The converted value is %lf %s.\n", value * conversions[i].value, to_unit);
                    break;
                }
            }
            if (i == num_conversions) {
                printf("No conversion found.\n");
            }
        } else if (choice == 2) {
            break;
        } else {
            printf("Invalid choice.\n");
        }
    }
    return 0;
}