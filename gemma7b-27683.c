//Gemma-7B DATASET v1.0 Category: Unit converter ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_CONVERT_NUM 10

typedef struct Conversion
{
    char unit_from;
    char unit_to;
    double conversion_factor;
} Conversion;

Conversion conversions[] =
{
    {'m', 'km', 1000},
    {'g', 'kg', 1000},
    {'L', 'ml', 1000},
    {'a', 'ha', 1000},
    {'h', 'min', 60},
    {'min', 'hour', 60},
    {'s', 'min', 60},
    {'km/h', 'm/s', 3.6}
};

double convert_unit(double value, char from_unit, char to_unit)
{
    int i = 0;
    for (i = 0; i < MAX_CONVERT_NUM; i++)
    {
        if (conversions[i].unit_from == from_unit && conversions[i].unit_to == to_unit)
        {
            return value * conversions[i].conversion_factor;
        }
    }

    return -1;
}

int main()
{
    double value = 10;
    char from_unit = 'm';
    char to_unit = 'km';

    double converted_value = convert_unit(value, from_unit, to_unit);

    if (converted_value != -1)
    {
        printf("%lf %s is equal to %lf %s.\n", value, from_unit, converted_value, to_unit);
    }
    else
    {
        printf("Error: Unit conversion not found.\n");
    }

    return 0;
}