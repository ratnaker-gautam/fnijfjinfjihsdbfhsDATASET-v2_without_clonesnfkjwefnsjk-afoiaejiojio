//Gemma-7B DATASET v1.0 Category: Unit converter ; Style: standalone
#include <stdio.h>
#include <math.h>

void convert_units(float value, char from_unit, char to_unit)
{
    float conversion_factor = 1.0f;
    switch (from_unit)
    {
        case 'M':
            conversion_factor = 1000.0f;
            break;
        case 'kg':
            conversion_factor = 1000.0f;
            break;
        case 'g':
            conversion_factor = 1000.0f;
            break;
        case 'L':
            conversion_factor = 1000.0f;
            break;
        case 'km':
            conversion_factor = 1000.0f;
            break;
        case 'h':
            conversion_factor = 24.0f;
            break;
        case 'min':
            conversion_factor = 60.0f;
            break;
        case 's':
            conversion_factor = 1.0f;
            break;
    }

    switch (to_unit)
    {
        case 'M':
            value *= conversion_factor;
            break;
        case 'kg':
            value *= conversion_factor;
            break;
        case 'g':
            value *= conversion_factor;
            break;
        case 'L':
            value *= conversion_factor;
            break;
        case 'km':
            value *= conversion_factor;
            break;
        case 'h':
            value *= conversion_factor;
            break;
        case 'min':
            value *= conversion_factor;
            break;
        case 's':
            value *= conversion_factor;
            break;
    }

    printf("%f %s converted to %f %s is %f", value, from_unit, to_unit, conversion_factor, value * conversion_factor);
}

int main()
{
    convert_units(10.0f, 'kg', 'g');
    convert_units(20.0f, 'L', 'ml');
    convert_units(30.0f, 'km', 'M');
    convert_units(40.0f, 'h', 'min');

    return 0;
}