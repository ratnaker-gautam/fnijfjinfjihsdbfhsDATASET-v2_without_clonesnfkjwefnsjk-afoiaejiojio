//Gemma-7B DATASET v1.0 Category: Unit converter ; Style: standalone
#include <stdio.h>
#include <math.h>

void convert_units(double value, char from_unit, char to_unit)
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
        case 's':
            conversion_factor = 3600;
            break;
        default:
            printf("Invalid unit conversion.\n");
            return;
    }

    switch (to_unit)
    {
        case 'km':
            conversion_factor = 1000;
            break;
        case 'g':
            conversion_factor = 1000;
            break;
        case 'l':
            conversion_factor = 1000;
            break;
        case 'h':
            conversion_factor = 3600;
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
    convert_units(10, 'm', 'km');
    convert_units(20, 'kg', 'g');
    convert_units(30, 'L', 'l');
    convert_units(40, 's', 'h');

    return 0;
}