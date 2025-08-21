//Gemma-7B DATASET v1.0 Category: Unit converter ; Style: recursive
#include <stdio.h>
#include <math.h>

void unit_converter(double value, int from_unit, int to_unit)
{
    double conversion_factor;

    switch (from_unit)
    {
        case 0:
            conversion_factor = 1;
            break;
        case 1:
            conversion_factor = 1000;
            break;
        case 2:
            conversion_factor = 1600;
            break;
        case 3:
            conversion_factor = 2240;
            break;
        default:
            printf("Invalid unit conversion.\n");
            return;
    }

    switch (to_unit)
    {
        case 0:
            conversion_factor = 1;
            break;
        case 1:
            conversion_factor = 1000;
            break;
        case 2:
            conversion_factor = 1600;
            break;
        case 3:
            conversion_factor = 2240;
            break;
        default:
            printf("Invalid unit conversion.\n");
            return;
    }

    double converted_value = value * conversion_factor;

    printf("%f %s converted to %f %s is %f.\n", value, from_unit, to_unit, converted_value);
}

int main()
{
    unit_converter(10, 1, 2);
    unit_converter(20, 2, 3);
    unit_converter(30, 3, 0);

    return 0;
}