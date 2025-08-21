//Gemma-7B DATASET v1.0 Category: Unit converter ; Style: portable
#include <stdio.h>
#include <math.h>

void unit_converter(double value, char from_unit, char to_unit)
{
    double conversion_factor = 1;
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
    }

    switch (to_unit)
    {
        case 'm':
            conversion_factor = 1;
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
    }

    double converted_value = value * conversion_factor;

    printf("%f %s converted to %f %s is %f\n", value, from_unit, to_unit, converted_value);
}

int main()
{
    unit_converter(10, 'kg', 'm');
    unit_converter(100, 'L', 'km');
    unit_converter(1000, 'km', 'L');

    return 0;
}