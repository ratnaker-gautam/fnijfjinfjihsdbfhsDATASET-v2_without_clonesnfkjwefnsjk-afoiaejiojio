//MISTRAL-7B DATASET v1.0 Category: Unit converter ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

typedef struct {
    char name[20];
    double base;
    double conversionFactor;
} Unit;

Unit units[] = {
    {"Mile", 1609.34, 1.0},
    {"Kilometer", 1, 1000.0},
    {"Yard", 0.9144, 0.9144},
    {"Foot", 0.3048, 0.3048},
    {"Inch", 0.0254, 0.0254},
    {"Pound", 0.453592, 2.20462},
    {"Kilogram", 2.20462, 1.0},
    {"Stone", 6.35029, 14.0},
    {"Ounce", 0.0352736, 0.0625},
    {"Gram", 0.00220462, 453.592}
};

int findUnitIndex(char* unitName) {
    for (int i = 0; i < 11; i++) {
        if (strcmp(units[i].name, unitName) == 0) {
            return i;
        }
    }
    return -1;
}

void printMenu() {
    printf("Unit Converter Menu\n");
    printf("--------------------\n");
    printf("Select source unit:\n");
    for (int i = 0; i < 11; i++) {
        printf("%d. %s\n", i + 1, units[i].name);
    }
    printf("\n");
    printf("Enter your choice: ");
}

void convert(int sourceIndex, double value, int destIndex) {
    double result = value * (units[destIndex].conversionFactor / units[sourceIndex].conversionFactor);
    printf("%.2lf %s is equal to %.2lf %s\n", value, units[sourceIndex].name, result, units[destIndex].name);
}

int main() {
    char sourceUnitName[20], destUnitName[20];
    int sourceIndex, destIndex;
    double value;

    while (1) {
        printMenu();
        scanf("%d", &sourceIndex);
        if (sourceIndex > 12) {
            printf("Invalid choice! Please try again.\n");
            continue;
        }

        strcpy(sourceUnitName, units[sourceIndex].name);

        printf("Enter value in %s: ", sourceUnitName);
        scanf("%lf", &value);

        printMenu();
        scanf("%d", &destIndex);
        if (destIndex > 12) {
            printf("Invalid choice! Please try again.\n");
            continue;
        }

        strcpy(destUnitName, units[destIndex].name);

        convert(sourceIndex, value, destIndex);
    }

    return 0;
}