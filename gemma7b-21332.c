//Gemma-7B DATASET v1.0 Category: Unit converter ; Style: accurate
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
            conversion_factor = 2.2046;
            break;
        case 2:
            conversion_factor = 1.613;
            break;
        case 3:
            conversion_factor = 0.08618;
            break;
    }

    switch (to_unit)
    {
        case 0:
            conversion_factor = 1;
            break;
        case 1:
            conversion_factor = 0.45359;
            break;
        case 2:
            conversion_factor = 1.613;
            break;
        case 3:
            conversion_factor = 11.004;
            break;
    }

    double converted_value = value * conversion_factor;

    printf("%f %s converted to %f %s is %f", value, from_unit, to_unit, converted_value);
}

int main()
{
    unit_converter(10, 1, 2);

    return 0;
}