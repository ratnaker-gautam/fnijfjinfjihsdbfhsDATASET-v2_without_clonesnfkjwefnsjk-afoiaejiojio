//LLAMA2-13B DATASET v1.0 Category: Unit converter ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the unit types and their conversion factors
typedef enum {
    UNIT_NONE,
    UNIT_METRIC,
    UNIT_IMPERIAL,
    UNIT_OTHER
} UnitType;

typedef struct {
    char *name;
    double factor;
} UnitConversion;

#define MAX_UNITS 10

UnitConversion units[MAX_UNITS] = {
    {"meter", 1.0},
    {"kilometer", 1000.0},
    {"gram", 0.001},
    {"kilogram", 1000.0},
    {"liter", 1000.0},
    {"milliliter", 0.001},
    {"celsius", 1.0},
    {"fahrenheit", 1.8},
    {"inch", 2.54},
    {"foot", 12.0},
    {"yard", 36.0}
};

int main() {
    int choice;
    double value;
    UnitType from_unit, to_unit;

    do {
        printf("Unit Converter\n");
        printf("Enter the value: ");
        scanf("%lf", &value);

        printf("Enter the unit of measurement (m/k/g/l/etc.): ");
        scanf(" %c", &from_unit);

        printf("Enter the unit you want to convert to (m/k/g/l/etc.): ");
        scanf(" %c", &to_unit);

        if (from_unit == UNIT_NONE || to_unit == UNIT_NONE) {
            printf("Invalid input. Please try again.\n");
            continue;
        }

        for (int i = 0; i < MAX_UNITS; i++) {
            if (units[i].name == NULL) {
                break;
            }

            if (from_unit == units[i].name && to_unit == units[i].name) {
                printf("Value in %s is %f\n", units[i].name, value);
                break;
            }
        }

        if (from_unit == UNIT_OTHER) {
            printf("I don't understand that unit. Please use a valid unit.\n");
        } else if (to_unit == UNIT_OTHER) {
            printf("I don't understand that unit. Please use a valid unit.\n");
        } else {
            value = value * units[from_unit - '0'].factor / units[to_unit - '0'].factor;
            printf("Value in %s is %f\n", to_unit, value);
        }

        printf("Do you want to convert again (y/n)? ");
        scanf(" %c", &choice);
    } while (choice == 'y');

    return 0;
}