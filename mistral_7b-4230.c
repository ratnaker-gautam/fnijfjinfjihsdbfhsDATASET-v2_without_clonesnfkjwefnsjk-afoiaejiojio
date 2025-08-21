//MISTRAL-7B DATASET v1.0 Category: Unit converter ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>

#define _CRT_SECURE_NO_WARNINGS

typedef struct {
    float value;
    char unit[10];
} Unit;

Unit convertUnit(Unit base, Unit to, float factor) {
    Unit result;

    result.value = base.value * factor;
    strcpy(result.unit, to.unit);

    return result;
}

void printUnit(Unit unit) {
    printf("Value: %.2f %s\n", unit.value, unit.unit);
}

int main() {
    Unit lengthUnits[5] = {
        {1.0f, "Meters"},
        {1000.0f, "Kilometers"},
        {12.0f, "Feet"},
        {39.37f, "Inches"},
        {5280.0f, "Miles"}
    };

    Unit massUnits[3] = {
        {1.0f, "Kilograms"},
        {2.20462f, "Pounds"},
        {0.035274f, "Ounces"}
    };

    Unit baseUnit = {1.0f, "Meters"};
    Unit toUnit = {2.54f, "Centimeters"};
    Unit resultUnit;

    float factor = 100.0f;

    printf("\nLength Units:\n");
    for (int i = 0; i < 5; i++) {
        printUnit(lengthUnits[i]);
    }

    resultUnit = convertUnit(baseUnit, toUnit, factor / 100.0f);
    printf("\n%s is equal to %s:\n", baseUnit.unit, toUnit.unit);
    printUnit(resultUnit);

    printf("\n\nMass Units:\n");
    for (int i = 0; i < 3; i++) {
        printUnit(massUnits[i]);
    }

    baseUnit = lengthUnits[0];
    toUnit = massUnits[0];
    factor = 10000.0f;

    printf("\n%s is equal to:\n", baseUnit.unit);
    resultUnit = convertUnit(baseUnit, toUnit, factor / baseUnit.value);
    printUnit(resultUnit);

    return 0;
}