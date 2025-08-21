//Gemma-7B DATASET v1.0 Category: Unit converter ; Style: imaginative
#include <stdio.h>
#include <math.h>

void convert_units(float value, char from_unit, char to_unit)
{
    float conversion_factor;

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
            conversion_factor = 1 / 1000;
            break;
        case 'kg':
            conversion_factor = 1 / 1000;
            break;
        case 'l':
            conversion_factor = 1 / 1000;
            break;
        case 'g':
            conversion_factor = 1 / 1000;
            break;
        case 'h':
            conversion_factor = 1 / 24;
            break;
        case 'min':
            conversion_factor = 1 / 60;
            break;
        case 's':
            conversion_factor = 1;
            break;
    }

    value *= conversion_factor;

    printf("%f %s converted to %f %s is %f", value, from_unit, to_unit, conversion_factor, value * conversion_factor);
}

int main()
{
    convert_units(5, 'kg', 'g');
    convert_units(10, 'h', 'min');
    convert_units(20, 'l', 'ml');

    return 0;
}