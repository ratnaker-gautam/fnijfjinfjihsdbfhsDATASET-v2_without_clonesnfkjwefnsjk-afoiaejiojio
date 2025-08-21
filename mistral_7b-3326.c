//MISTRAL-7B DATASET v1.0 Category: Unit converter ; Style: Alan Turing
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

typedef struct {
    char *name;
    double conversionFactor;
} Unit;

Unit units[] = {
    {"meter", 1.0},
    {"kilometer", 1000.0},
    {"mile", 1609.34},
    {"foot", 0.3048},
    {"inch", 0.0254},
};

int findUnitIndex(char *unitName, Unit units[], int unitsCount) {
    for (int i = 0; i < unitsCount; i++) {
        if (strcmp(units[i].name, unitName) == 0) {
            return i;
        }
    }
    return -1;
}

void convertUnit(char *inputUnit, char *outputUnit, double value, Unit units[]) {
    int inputIndex = findUnitIndex(inputUnit, units, sizeof(units) / sizeof(Unit));
    int outputIndex = findUnitIndex(outputUnit, units, sizeof(units) / sizeof(Unit));

    if (inputIndex == -1 || outputIndex == -1) {
        printf("Invalid units!\n");
        return;
    }

    double conversionFactor = units[outputIndex].conversionFactor / units[inputIndex].conversionFactor;
    double result = value * conversionFactor;

    printf("%.2f %s is equal to %.2f %s\n", value, inputUnit, result, outputUnit);
}

int main(int argc, char *argv[]) {
    if (argc != 5) {
        printf("Usage: %s <value> <inputUnit> <outputUnit>\n", argv[0]);
        return 1;
    }

    double value = atof(argv[1]);
    char *inputUnit = argv[2];
    char *outputUnit = argv[3];
    convertUnit(inputUnit, outputUnit, value, units);

    return 0;
}