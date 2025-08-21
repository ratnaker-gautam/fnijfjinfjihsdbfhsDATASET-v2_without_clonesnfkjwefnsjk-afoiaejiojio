//Falcon-180B DATASET v1.0 Category: Unit converter ; Style: real-life
#include <stdio.h>

#define NUM_UNITS 10

typedef struct {
    char symbol[3];
    double conversion_factor;
} Unit;

void main() {
    Unit units[NUM_UNITS] = {{"m", 1.0}, {"cm", 0.01}, {"mm", 0.001}, {"km", 1000.0},
                            {"g", 1.0}, {"kg", 1000.0}, {"lb", 0.453592}, {"oz", 0.0283495},
                            {"l", 1.0}, {"ml", 0.001}, {"gal", 3.78541}};

    int choice;

    printf("Welcome to the Unit Converter!\n");
    printf("Please choose a unit to convert from:\n");

    for (int i = 0; i < NUM_UNITS; i++) {
        printf("%d. %s\n", i + 1, units[i].symbol);
    }

    scanf("%d", &choice);

    double value, result;
    char from_unit[3], to_unit[3];

    printf("Enter the value to convert: ");
    scanf("%lf", &value);

    printf("Enter the unit of the value: ");
    scanf("%s", from_unit);

    printf("Enter the unit to convert to: ");
    scanf("%s", to_unit);

    for (int i = 0; i < NUM_UNITS; i++) {
        if (strcmp(from_unit, units[i].symbol) == 0) {
            for (int j = 0; j < NUM_UNITS; j++) {
                if (strcmp(to_unit, units[j].symbol) == 0) {
                    result = value * units[i].conversion_factor / units[j].conversion_factor;
                    printf("The converted value is: %lf %s\n", result, units[j].symbol);
                    break;
                }
            }
            break;
        }
    }
}