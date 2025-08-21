//Gemma-7B DATASET v1.0 Category: Unit converter ; Style: happy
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
            conversion_factor = 4/3;
            break;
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
            conversion_factor = 3/4;
            break;
    }

    double converted_value = value * conversion_factor;

    printf("Converted value: %.2lf %s to %.2lf %s\n", value, from_unit, converted_value, to_unit);
}

int main()
{
    unit_converter(5, 1, 0);
    unit_converter(10, 2, 3);
    unit_converter(15, 3, 1);

    return 0;
}