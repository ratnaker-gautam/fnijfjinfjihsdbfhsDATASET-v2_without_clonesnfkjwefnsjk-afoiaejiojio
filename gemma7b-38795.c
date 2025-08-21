//Gemma-7B DATASET v1.0 Category: Unit converter ; Style: modular
#include <stdio.h>
#include <math.h>

#define MAX_CONVERT_UNITS 5

typedef struct Unit
{
    char name[20];
    double conversion_factor;
} Unit;

Unit units[MAX_CONVERT_UNITS] =
{
    {"Meter", 1.0},
    {"Centimeter", 0.01},
    {"Mile", 1.609},
    {"Yard", 0.9144},
    {"Foot", 0.3281}
};

double convert_units(double value, char from_unit, char to_unit)
{
    int i = 0;
    double factor = 1.0;

    for (i = 0; i < MAX_CONVERT_UNITS; i++)
    {
        if (strcmp(units[i].name, from_unit) == 0)
        {
            factor = units[i].conversion_factor;
        }
    }

    for (i = 0; i < MAX_CONVERT_UNITS; i++)
    {
        if (strcmp(units[i].name, to_unit) == 0)
        {
            value *= units[i].conversion_factor;
        }
    }

    return value;
}

int main()
{
    double value = 10.0;
    char from_unit = 'M';
    char to_unit = 'Y';

    double converted_value = convert_units(value, from_unit, to_unit);

    printf("Converted value: %.2lf %s", converted_value, to_unit);

    return 0;
}