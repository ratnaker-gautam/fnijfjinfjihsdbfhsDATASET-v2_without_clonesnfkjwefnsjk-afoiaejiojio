//GPT-4o-mini DATASET v1.0 Category: Unit converter ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>

typedef enum {
    LENGTH,
    WEIGHT,
    VOLUME,
    TEMPERATURE,
    NONE
} UnitCategory;

typedef enum {
    METER,
    KILOMETER,
    MILE,
    GRAM,
    KILOGRAM,
    POUND,
    LITER,
    MILLILITER,
    GALLON,
    CELSIUS,
    FAHRENHEIT,
    KELVIN,
    INVALID
} UnitType;

typedef struct {
    UnitType type;
    char *name;
    UnitCategory category;
    double conversionFactorToBase;
} Unit;

Unit units[] = {
    {METER, "Meter", LENGTH, 1.0},
    {KILOMETER, "Kilometer", LENGTH, 1000.0},
    {MILE, "Mile", LENGTH, 1609.34},
    {GRAM, "Gram", WEIGHT, 0.001},
    {KILOGRAM, "Kilogram", WEIGHT, 1.0},
    {POUND, "Pound", WEIGHT, 0.453592},
    {LITER, "Liter", VOLUME, 0.001},
    {MILLILITER, "Milliliter", VOLUME, 0.000001},
    {GALLON, "Gallon", VOLUME, 0.00378541},
    {CELSIUS, "Celsius", TEMPERATURE, 1.0},
    {FAHRENHEIT, "Fahrenheit", TEMPERATURE, (0.555556)},
    {KELVIN, "Kelvin", TEMPERATURE, 1.0},
    {INVALID, "Invalid", NONE, 0.0}
};

void printUnits(UnitCategory category) {
    printf("Available Units:\n");
    for (int i = 0; i < sizeof(units)/sizeof(units[0]); i++) {
        if (units[i].category == category) {
            printf(" - %s\n", units[i].name);
        }
    }
}

double convert(double value, UnitType from, UnitType to) {
    if (units[from].category == units[to].category) {
        if (units[from].category == LENGTH) {
            return value * (units[from].conversionFactorToBase / units[to].conversionFactorToBase);
        } else if (units[from].category == WEIGHT) {
            return value * (units[from].conversionFactorToBase / units[to].conversionFactorToBase);
        } else if (units[from].category == VOLUME) {
            return value * (units[from].conversionFactorToBase / units[to].conversionFactorToBase);
        } else if (units[from].category == TEMPERATURE) {
            if (from == CELSIUS && to == FAHRENHEIT) {
                return value * 1.8 + 32;
            } else if (from == FAHRENHEIT && to == CELSIUS) {
                return (value - 32) / 1.8;
            } else if (from == CELSIUS && to == KELVIN) {
                return value + 273.15;
            } else if (from == KELVIN && to == CELSIUS) {
                return value - 273.15;
            } else if (from == FAHRENHEIT && to == KELVIN) {
                return (value - 32) / 1.8 + 273.15;
            } else if (from == KELVIN && to == FAHRENHEIT) {
                return (value - 273.15) * 1.8 + 32;
            }
        }
    }
    return 0.0; 
}

UnitType getUnitType() {
    char input[50];
    printf("Enter the unit type (length, weight, volume, temperature): ");
    fgets(input, sizeof(input), stdin);
    
    if (strstr(input, "length")) return METER; // Returns first for example
    else if (strstr(input, "weight")) return KILOGRAM; // Returns first for example
    else if (strstr(input, "volume")) return LITER; // Returns first for example
    else if (strstr(input, "temperature")) return CELSIUS; // Returns first for example

    return INVALID;
}

int main() {
    double value, convertedValue;
    UnitType fromUnit, toUnit;
    UnitCategory cat;

    while (1) {
        cat = getUnitType();

        if (cat == LENGTH) {
            printUnits(LENGTH);
            printf("Enter from unit index and value: ");
            scanf("%d %lf", (int *)&fromUnit, &value);
            printf("Enter to unit index: ");
            scanf("%d", (int *)&toUnit);
        } else if (cat == WEIGHT) {
            printUnits(WEIGHT);
            printf("Enter from unit index and value: ");
            scanf("%d %lf", (int *)&fromUnit, &value);
            printf("Enter to unit index: ");
            scanf("%d", (int *)&toUnit);
        } else if (cat == VOLUME) {
            printUnits(VOLUME);
            printf("Enter from unit index and value: ");
            scanf("%d %lf", (int *)&fromUnit, &value);
            printf("Enter to unit index: ");
            scanf("%d", (int *)&toUnit);
        } else if (cat == TEMPERATURE) {
            printUnits(TEMPERATURE);
            printf("Enter from unit index and value: ");
            scanf("%d %lf", (int *)&fromUnit, &value);
            printf("Enter to unit index: ");
            scanf("%d", (int *)&toUnit);
        } else {
            printf("Invalid unit category!\n");
            continue;
        }
        
        convertedValue = convert(value, fromUnit, toUnit);
        printf("Converted Value: %.6lf\n", convertedValue);
    }

    return 0;
}