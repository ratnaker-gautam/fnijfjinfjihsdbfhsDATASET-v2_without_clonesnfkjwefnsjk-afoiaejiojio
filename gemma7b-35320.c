//Gemma-7B DATASET v1.0 Category: Unit converter ; Style: portable
#include <stdio.h>
#include <math.h>

void convert_unit(double value, char from_unit, char to_unit)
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
        case 'l':
            conversion_factor = 1000;
            break;
        case 'g':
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
            value *= conversion_factor;
            break;
        case 'kg':
            value *= conversion_factor;
            break;
        case 'l':
            value *= conversion_factor;
            break;
        case 'g':
            value *= conversion_factor;
            break;
        case 'h':
            value /= conversion_factor;
            break;
        case 'min':
            value /= conversion_factor;
            break;
        case 's':
            value *= conversion_factor;
            break;
    }

    printf("%f %s converted to %f %s is %f", value, from_unit, to_unit, conversion_factor, value * conversion_factor);
}

int main()
{
    convert_unit(10, 'kg', 'g');
    convert_unit(5, 'h', 'min');
    convert_unit(2, 's', 'h');

    return 0;
}