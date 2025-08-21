//Gemma-7B DATASET v1.0 Category: Unit converter ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

void convert_unit(float value, char from_unit, char to_unit)
{
    float factor = 0;
    switch (from_unit)
    {
        case 'm':
            factor = 1000;
            break;
        case 'kg':
            factor = 1000;
            break;
        case 'g':
            factor = 1000;
            break;
        case 'L':
            factor = 1000;
            break;
        case 'ml':
            factor = 1000;
            break;
        default:
            printf("Error: Invalid unit conversion.\n");
            return;
    }

    switch (to_unit)
    {
        case 'm':
            factor = 0.001;
            break;
        case 'kg':
            factor = 0.001;
            break;
        case 'g':
            factor = 0.001;
            break;
        case 'L':
            factor = 1000;
            break;
        case 'ml':
            factor = 1000;
            break;
        default:
            printf("Error: Invalid unit conversion.\n");
            return;
    }

    value *= factor;

    printf("%f %s converted to %f %s is %f.\n", value, from_unit, to_unit, factor, value * factor);
}

int main()
{
    float value = 10;
    char from_unit = 'kg';
    char to_unit = 'g';

    convert_unit(value, from_unit, to_unit);

    return 0;
}