//MISTRAL-7B DATASET v1.0 Category: Unit converter ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    char *name;
    double conversionFactor;
} Unit;

void printMenu(Unit units[], int numUnits) {
    int i;
    printf("Unit Converter\n");
    printf("------------------------\n");
    for (i = 0; i < numUnits; i++) {
        printf("%d. %s\n", i + 1, units[i].name);
    }
    printf("------------------------\n");
    printf("Enter the number of the unit you want to convert from, followed by the number of the unit you want to convert to: ");
}

int main() {
    Unit units[] = {
        {"Kilograms", 0.00220462},
        {"Pounds", 0.453592},
        {"Meters", 3.28084},
        {"Feet", 0.3048},
        {"Liters", 0.264172},
        {"Gallons", 3.78541},
        {"Degrees Celsius", 1.0},
        {"Degrees Fahrenheit", 1.8},
    };
    int numUnits = sizeof(units) / sizeof(Unit);

    int choice1, choice2;
    double value, convertedValue;

    while (1) {
        printMenu(units, numUnits);
        scanf("%d %d", &choice1, &choice2);

        if (choice1 < 1 || choice1 > numUnits || choice2 < 1 || choice2 > numUnits) {
            printf("Invalid choice. Please try again.\n");
            continue;
        }

        printf("Enter the value you want to convert: ");
        scanf("%lf", &value);

        convertedValue = value * (units[choice1 - 1].conversionFactor / units[choice2 - 1].conversionFactor);
        printf("%.2lf %s is equal to %.2lf %s.\n", value, units[choice1 - 1].name, convertedValue, units[choice2 - 1].name);
    }

    return 0;
}