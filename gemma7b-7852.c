//Gemma-7B DATASET v1.0 Category: Unit converter ; Style: complete
#include <stdio.h>
#include <math.h>

void UnitConverter(float value, char unit_from, char unit_to)
{
    float conversion_factor = 1.0f;

    switch (unit_from)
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

    switch (unit_to)
    {
        case 'm':
            conversion_factor = 1.0f;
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

    value *= conversion_factor;

    printf("%f %s converted to %f %s is %f\n", value, unit_from, unit_to, value * conversion_factor, value * conversion_factor);
}

int main()
{
    UnitConverter(10.0f, 'kg', 'g');
    UnitConverter(20.0f, 'm', 'km');
    UnitConverter(30.0f, 'L', 'g');

    return 0;
}