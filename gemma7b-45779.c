//Gemma-7B DATASET v1.0 Category: Unit converter ; Style: careful
#include <stdio.h>
#include <math.h>

void convert_unit(float value, char from_unit, char to_unit)
{
    float factor = 0;
    switch (from_unit)
    {
        case 'm':
            switch (to_unit)
            {
                case 'kg':
                    factor = 1000;
                    break;
                case 'g':
                    factor = 1000000;
                    break;
                case 't':
                    factor = 1000000000;
                    break;
            }
            break;
        case 'kg':
            switch (to_unit)
            {
                case 'm':
                    factor = 0.001;
                    break;
                case 'g':
                    factor = 1000;
                    break;
                case 't':
                    factor = 1000000;
                    break;
            }
            break;
        case 'g':
            switch (to_unit)
            {
                case 'm':
                    factor = 0.000001;
                    break;
                case 'kg':
                    factor = 0.001;
                    break;
                case 't':
                    factor = 1000000;
                    break;
            }
            break;
        case 't':
            switch (to_unit)
            {
                case 'm':
                    factor = 0.0000001;
                    break;
                case 'kg':
                    factor = 0.000001;
                    break;
                case 'g':
                    factor = 0.001;
                    break;
            }
            break;
    }

    value *= factor;

    printf("%f %s converted to %f %s is %f\n", value, from_unit, to_unit, factor, value * factor);
}

int main()
{
    convert_unit(10, 'm', 'kg');
    convert_unit(20, 'kg', 'g');
    convert_unit(30, 'g', 't');

    return 0;
}