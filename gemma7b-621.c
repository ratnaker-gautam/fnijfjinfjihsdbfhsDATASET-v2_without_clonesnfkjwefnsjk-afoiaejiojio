//Gemma-7B DATASET v1.0 Category: Unit converter ; Style: active
#include <stdio.h>
#include <stdlib.h>

void convert_units(float value, char from_unit, char to_unit)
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
        case 'g':
            conversion_factor = 1000.0f;
            break;
        case 'L':
            conversion_factor = 1000.0f;
            break;
        default:
            printf("Invalid unit conversion.\n");
            exit(1);
    }

    switch (to_unit)
    {
        case 'm':
            conversion_factor = 0.001f;
            break;
        case 'kg':
            conversion_factor = 0.001f;
            break;
        case 'g':
            conversion_factor = 0.001f;
            break;
        case 'L':
            conversion_factor = 0.001f;
            break;
        default:
            printf("Invalid unit conversion.\n");
            exit(1);
    }

    value *= conversion_factor;

    printf("%f %s converted to %f %s is %f.\n", value, from_unit, to_unit, conversion_factor, value * conversion_factor);
}

int main()
{
    convert_units(10.0f, 'kg', 'g');
    convert_units(20.0f, 'L', 'm');

    return 0;
}