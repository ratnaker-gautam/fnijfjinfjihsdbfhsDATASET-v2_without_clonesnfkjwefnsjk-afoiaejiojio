//Gemma-7B DATASET v1.0 Category: Unit converter ; Style: beginner-friendly
#include <stdio.h>
#include <math.h>

void convert_unit(float value, char from_unit, char to_unit)
{
    float conversion_factor = 0.0f;

    switch (from_unit)
    {
        case 'm':
            conversion_factor = 1000.0f;
            break;
        case 'kg':
            conversion_factor = 1000.0f;
            break;
        case 'L':
            conversion_factor = 1000.0f;
            break;
        case 'g':
            conversion_factor = 1000.0f;
            break;
        case 'km':
            conversion_factor = 1000.0f;
            break;
    }

    switch (to_unit)
    {
        case 'm':
            conversion_factor = 0.001f;
            break;
        case 'kg':
            conversion_factor = 0.001f;
            break;
        case 'L':
            conversion_factor = 0.001f;
            break;
        case 'g':
            conversion_factor = 0.001f;
            break;
        case 'km':
            conversion_factor = 0.001f;
            break;
    }

    value *= conversion_factor;

    printf("%f %s converted to %f %s is %f", value, from_unit, to_unit, conversion_factor, value * conversion_factor);
}

int main()
{
    float value = 10.0f;
    char from_unit = 'kg';
    char to_unit = 'm';

    convert_unit(value, from_unit, to_unit);

    return 0;
}