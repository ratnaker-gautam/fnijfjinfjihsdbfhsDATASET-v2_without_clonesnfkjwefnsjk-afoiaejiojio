//GPT-4o-mini DATASET v1.0 Category: Unit converter ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_UNITS 10

typedef struct {
    char name[20];
    double conversionFactor;
} Unit;

typedef struct {
    Unit units[MAX_UNITS];
    int unitCount;
} UnitConverter;

void initializeUnitConverter(UnitConverter *converter) {
    converter->unitCount = 0;

    // Adding length units
    strcpy(converter->units[converter->unitCount].name, "meters");
    converter->units[converter->unitCount].conversionFactor = 1.0; // base unit
    converter->unitCount++;

    strcpy(converter->units[converter->unitCount].name, "kilometers");
    converter->units[converter->unitCount].conversionFactor = 1000.0;
    converter->unitCount++;

    strcpy(converter->units[converter->unitCount].name, "centimeters");
    converter->units[converter->unitCount].conversionFactor = 0.01;
    converter->unitCount++;

    strcpy(converter->units[converter->unitCount].name, "millimeters");
    converter->units[converter->unitCount].conversionFactor = 0.001;
    converter->unitCount++;

    // Adding weight units
    strcpy(converter->units[converter->unitCount].name, "grams");
    converter->units[converter->unitCount].conversionFactor = 1.0; // base unit
    converter->unitCount++;

    strcpy(converter->units[converter->unitCount].name, "kilograms");
    converter->units[converter->unitCount].conversionFactor = 1000.0;
    converter->unitCount++;

    strcpy(converter->units[converter->unitCount].name, "milligrams");
    converter->units[converter->unitCount].conversionFactor = 0.001;
    converter->unitCount++;
}

void printUnits(UnitConverter *converter) {
    printf("Available Units:\n");
    for (int i = 0; i < converter->unitCount; i++) {
        printf("%d. %s\n", i + 1, converter->units[i].name);
    }
}

double convertValue(double value, double fromFactor, double toFactor) {
    return value * (fromFactor / toFactor);
}

int getUnitIndex(UnitConverter *converter, const char *unitName) {
    for (int i = 0; i < converter->unitCount; i++) {
        if (strcmp(converter->units[i].name, unitName) == 0) {
            return i;
        }
    }
    return -1;
}

void performConversion(UnitConverter *converter) {
    char fromUnit[20], toUnit[20];
    double value;

    printf("Enter value to convert: ");
    scanf("%lf", &value);
    printf("Enter unit to convert from: ");
    scanf("%s", fromUnit);
    printf("Enter unit to convert to: ");
    scanf("%s", toUnit);

    int fromIndex = getUnitIndex(converter, fromUnit);
    int toIndex = getUnitIndex(converter, toUnit);

    if (fromIndex == -1 || toIndex == -1) {
        printf("Error: Invalid unit specified.\n");
        return;
    }

    double result = convertValue(value, converter->units[fromIndex].conversionFactor, converter->units[toIndex].conversionFactor);
    printf("Converted Value: %.4f %s\n", result, toUnit);
}

int main() {
    UnitConverter converter;
    initializeUnitConverter(&converter);

    while (1) {
        printUnits(&converter);
        performConversion(&converter);

        char again[3];
        printf("Do you want to convert another value? (yes/no): ");
        scanf("%s", again);
        if (strcmp(again, "no") == 0) {
            break;
        }
    }

    return 0;
}