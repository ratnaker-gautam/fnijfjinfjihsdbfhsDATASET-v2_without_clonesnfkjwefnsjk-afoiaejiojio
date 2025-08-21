//Gemma-7B DATASET v1.0 Category: Unit converter ; Style: recursive
#include <stdio.h>
#include <stdlib.h>

void unit_converter(float value, char from_unit, char to_unit)
{
    float conversion_factor;
    char units[20];

    switch (from_unit)
    {
        case 'm':
            units[0] = 'm';
            units[1] = 'kg';
            conversion_factor = 1000;
            break;
        case 'kg':
            units[0] = 'kg';
            units[1] = 'g';
            conversion_factor = 1000;
            break;
        case 'g':
            units[0] = 'g';
            units[1] = 'mg';
            conversion_factor = 1000;
            break;
        case 'L':
            units[0] = 'L';
            units[1] = 'ml';
            conversion_factor = 1000;
            break;
        case 'ml':
            units[0] = 'ml';
            units[1] = 'dl';
            conversion_factor = 1000;
            break;
        case 'dl':
            units[0] = 'dl';
            units[1] = 'L';
            conversion_factor = 1000;
            break;
    }

    switch (to_unit)
    {
        case 'm':
            units[2] = 'm';
            conversion_factor = 1;
            break;
        case 'kg':
            units[2] = 'kg';
            conversion_factor = 1000;
            break;
        case 'g':
            units[2] = 'g';
            conversion_factor = 1000;
            break;
        case 'L':
            units[2] = 'L';
            conversion_factor = 1000;
            break;
        case 'ml':
            units[2] = 'ml';
            conversion_factor = 1000;
            break;
        case 'dl':
            units[2] = 'dl';
            conversion_factor = 1000;
            break;
    }

    value *= conversion_factor;
    printf("%f %s converted to %f %s is %f", value, units[0] + units[1], units[2], value * conversion_factor, units[0] + units[1]);
    printf("\n");
}

int main()
{
    unit_converter(10, 'kg', 'g');
    unit_converter(20, 'L', 'ml');
    unit_converter(30, 'g', 'kg');

    return 0;
}