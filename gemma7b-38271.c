//Gemma-7B DATASET v1.0 Category: Unit converter ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159

void unit_converter(double value, char from_unit, char to_unit)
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
        case 'g':
            conversion_factor = 1000;
            break;
        case 'a':
            conversion_factor = PI / 180;
            break;
        case 'h':
            conversion_factor = 24;
            break;
        default:
            printf("Invalid unit conversion.\n");
            return;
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
        case 'g':
            conversion_factor = 1000;
            break;
        case 'a':
            conversion_factor = 180 / PI;
            break;
        case 'h':
            conversion_factor = 1 / 24;
            break;
        default:
            printf("Invalid unit conversion.\n");
            return;
    }

    double converted_value = value * conversion_factor;

    printf("%f %s converted to %f %s is %f.\n", value, from_unit, converted_value, to_unit, converted_value);
}

int main()
{
    unit_converter(10, 'kg', 'm');
    unit_converter(5, 'a', 'h');
    unit_converter(20, 'L', 'g');

    return 0;
}