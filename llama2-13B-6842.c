//LLAMA2-13B DATASET v1.0 Category: Unit converter ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define UNIT_CONVERTER_MAX_UNITS 10
#define UNIT_CONVERTER_MAX_DECIMAL_PLACES 3

// Define the units and their symbols
typedef struct {
    char *name;
    char *symbol;
} unit_t;

unit_t units[] = {
    {"meter", "m"},
    {"kilometer", "km"},
    {"centimeter", "cm"},
    {" millimeter", "mm"},
    {"foot", "ft"},
    {"yard", "yd"},
    {"mile", "mi"},
    {"inch", "in"},
    {"pound", "lb"}
};

// Define the conversion factors
typedef struct {
    double from;
    double to;
} conv_factor_t;

conv_factor_t conv_factors[] = {
    {1, 100}, // meter to centimeter
    {1, 1000}, // meter to millimeter
    {1, 1.001}, // meter to foot
    {1, 1.001}, // meter to yard
    {1, 1.609}, // meter to mile
    {1, 12}, // inch to foot
    {1, 2048}, // inch to yard
    {1, 3600}, // inch to mile
    {1, 16.344}, // pound to kilogram
};

// Function to convert a value from one unit to another
double unit_convert(double value, unit_t from_unit, unit_t to_unit) {
    int i = 0;
    for (i = 0; i < sizeof(units) / sizeof(units[0]); i++) {
        if (from_unit.name == units[i].name) break;
    }
    if (i == sizeof(units) / sizeof(units[0])) {
        printf("Error: Unknown unit %s\n", from_unit.name);
        return 0;
    }
    for (i = 0; i < sizeof(conv_factors) / sizeof(conv_factors[0]); i++) {
        if (to_unit.name == units[i].name) break;
    }
    if (i == sizeof(conv_factors) / sizeof(conv_factors[0])) {
        printf("Error: Unknown unit %s\n", to_unit.name);
        return 0;
    }
    return value * conv_factors[i].from / conv_factors[i].to;
}

int main() {
    double value = 5.678;
    unit_t from_unit = {"meter", "m"};
    unit_t to_unit = {"foot", "ft"};

    printf("Value in meter: %f\n", value);
    value = unit_convert(value, from_unit, to_unit);
    printf("Value in foot: %f\n", value);

    return 0;
}