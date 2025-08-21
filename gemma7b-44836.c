//Gemma-7B DATASET v1.0 Category: Unit converter ; Style: lively
#include <stdio.h>
#include <math.h>

void convert_unit(float value, char from_unit, char to_unit)
{
    float factor = 1;
    switch (from_unit)
    {
        case 'm':
            factor = 1000;
            break;
        case 'kg':
            factor = 1000;
            break;
        case 'l':
            factor = 1000;
            break;
        case 'km':
            factor = 1000;
            break;
        case 'g':
            factor = 1000;
            break;
    }

    switch (to_unit)
    {
        case 'm':
            factor = 1 / 1000;
            break;
        case 'kg':
            factor = 1 / 1000;
            break;
        case 'l':
            factor = 1 / 1000;
            break;
        case 'km':
            factor = 1 / 1000;
            break;
        case 'g':
            factor = 1 / 1000;
            break;
    }

    value *= factor;
    printf("%f %s converted to %f %s is %f\n", value, from_unit, to_unit, factor, value * factor);
}

int main()
{
    convert_unit(10, 'kg', 'g');
    convert_unit(20, 'l', 'm');
    convert_unit(30, 'km', 'km');
    return 0;
}