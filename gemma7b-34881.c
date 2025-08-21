//Gemma-7B DATASET v1.0 Category: Unit converter ; Style: protected
#include <stdio.h>
#include <stdlib.h>

void protected_unit_converter(float value, int from_unit, int to_unit)
{
    float conversion_factor;

    switch (from_unit)
    {
        case 1:
            conversion_factor = 1.613;
            break;
        case 2:
            conversion_factor = 0.625;
            break;
        case 3:
            conversion_factor = 0.0833;
            break;
        default:
            printf("Invalid unit conversion.\n");
            return;
    }

    switch (to_unit)
    {
        case 1:
            conversion_factor = 1.613;
            break;
        case 2:
            conversion_factor = 0.625;
            break;
        case 3:
            conversion_factor = 0.0833;
            break;
        default:
            printf("Invalid unit conversion.\n");
            return;
    }

    float converted_value = value * conversion_factor;

    printf("Converted value: %.2f %s to %.2f %s\n", value, from_unit, converted_value, to_unit);
}

int main()
{
    protected_unit_converter(50, 1, 2);
    protected_unit_converter(20, 2, 3);

    return 0;
}