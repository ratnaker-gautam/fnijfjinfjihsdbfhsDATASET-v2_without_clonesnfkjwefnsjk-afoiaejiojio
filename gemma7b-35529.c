//Gemma-7B DATASET v1.0 Category: Unit converter ; Style: calm
#include <stdio.h>
#include <math.h>

void convert_units(double value, char from_unit, char to_unit)
{
    double conversion_factor = 0;

    switch (from_unit)
    {
        case 'm':
            conversion_factor = 1000;
            break;
        case 'kg':
            conversion_factor = 1000;
            break;
        case 'g':
            conversion_factor = 1000;
            break;
        case 'L':
            conversion_factor = 1000;
            break;
        case 'h':
            conversion_factor = 24;
            break;
        case 'min':
            conversion_factor = 60;
            break;
        case 's':
            conversion_factor = 1;
            break;
    }

    switch (to_unit)
    {
        case 'm':
            conversion_factor = 1 / conversion_factor;
            break;
        case 'kg':
            conversion_factor = 1 / conversion_factor;
            break;
        case 'g':
            conversion_factor = 1 / conversion_factor;
            break;
        case 'L':
            conversion_factor = 1 / conversion_factor;
            break;
        case 'h':
            conversion_factor = 1 / conversion_factor;
            break;
        case 'min':
            conversion_factor = 1 / conversion_factor;
            break;
        case 's':
            conversion_factor = 1;
            break;
    }

    double converted_value = value * conversion_factor;

    printf("%f %s converted to %f %s is %f\n", value, from_unit, to_unit, converted_value);
}

int main()
{
    convert_units(10, 'kg', 'g');
    convert_units(20, 'h', 'min');
    convert_units(30, 's', 'h');

    return 0;
}