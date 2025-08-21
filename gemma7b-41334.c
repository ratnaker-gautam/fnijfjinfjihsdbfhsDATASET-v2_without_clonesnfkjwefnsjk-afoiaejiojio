//Gemma-7B DATASET v1.0 Category: Unit converter ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>

void convert_unit(int unit_from, int unit_to, double value)
{
    double conversion_factor;
    switch (unit_from)
    {
        case 1:
            switch (unit_to)
            {
                case 2:
                    conversion_factor = 10;
                    break;
                case 3:
                    conversion_factor = 1000;
                    break;
            }
            break;
        case 2:
            switch (unit_to)
            {
                case 1:
                    conversion_factor = 0.1;
                    break;
                case 3:
                    conversion_factor = 10;
                    break;
            }
            break;
        case 3:
            switch (unit_to)
            {
                case 1:
                    conversion_factor = 0.001;
                    break;
                case 2:
                    conversion_factor = 0.1;
                    break;
            }
            break;
    }

    double converted_value = value * conversion_factor;

    printf("Converted value: %.2lf %s", converted_value, unit_to_string(unit_to));
}

int unit_to_string(int unit)
{
    switch (unit)
    {
        case 1:
            return 'm';
        case 2:
            return 'L';
        case 3:
            return 'k';
    }
}

int main()
{
    convert_unit(1, 2, 10);
    convert_unit(2, 3, 20);
    convert_unit(3, 1, 30);

    return 0;
}