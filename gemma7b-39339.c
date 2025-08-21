//Gemma-7B DATASET v1.0 Category: Unit converter ; Style: energetic
#include <stdio.h>
#include <math.h>

#define PI 3.14159

void convert_units(double value, char from_unit, char to_unit)
{
    double conversion_factor;

    switch (from_unit)
    {
        case 'm':
            conversion_factor = 1000;
            break;
        case 'kg':
            conversion_factor = 1000;
            break;
        case 'L':
            conversion_factor = 1000;
            break;
        case 'km':
            conversion_factor = 1000;
            break;
        case 'h':
            conversion_factor = 3600;
            break;
        case 's':
            conversion_factor = 1;
            break;
    }

    switch (to_unit)
    {
        case 'm':
            conversion_factor = 1 / 1000;
            break;
        case 'kg':
            conversion_factor = 1 / 1000;
            break;
        case 'L':
            conversion_factor = 1 / 1000;
            break;
        case 'km':
            conversion_factor = 1 / 1000;
            break;
        case 'h':
            conversion_factor = 1 / 3600;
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
    convert_units(10, 'kg', 'm');
    convert_units(5, 'L', 'km');
    convert_units(20, 'h', 's');

    return 0;
}