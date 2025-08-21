//Gemma-7B DATASET v1.0 Category: Unit converter ; Style: realistic
#include <stdio.h>
#include <math.h>

void convert_units(float value, char from_unit, char to_unit)
{
    float factor = 1.0f;
    switch (from_unit)
    {
        case 'm':
            switch (to_unit)
            {
                case 'km':
                    factor = 1000.0f;
                    break;
                case 'hm':
                    factor = 100.0f;
                    break;
                case 'dm':
                    factor = 10.0f;
                    break;
                case 'cm':
                    factor = 1.0f;
                    break;
            }
            break;
        case 'kg':
            switch (to_unit)
            {
                case 't':
                    factor = 1000.0f;
                    break;
                case 'q':
                    factor = 100.0f;
                    break;
                case 'g':
                    factor = 0.001f;
                    break;
            }
            break;
        case 'L':
            switch (to_unit)
            {
                case 'ml':
                    factor = 1000.0f;
                    break;
                case 'dl':
                    factor = 1000.0f / 2.0f;
                    break;
                case 'gal':
                    factor = 3.785f;
                    break;
            }
            break;
    }

    value *= factor;
    printf("%f %s converted to %f %s is %f\n", value, from_unit, to_unit, factor, value * factor);
}

int main()
{
    convert_units(10.0f, 'm', 'km');
    convert_units(20.0f, 'kg', 'g');
    convert_units(5.0f, 'L', 'ml');

    return 0;
}