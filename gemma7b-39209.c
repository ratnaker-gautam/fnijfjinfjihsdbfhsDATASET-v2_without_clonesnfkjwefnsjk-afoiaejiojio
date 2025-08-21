//Gemma-7B DATASET v1.0 Category: Unit converter ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void convert_unit(char *unit_from, char *unit_to, double value)
{
    double factor = 0;
    char *units[] = {"kg", "g", "mg", "t", "L", "ml", "cm", "dm", "km", "s", "min", "h"};

    for (int i = 0; i < 11; i++)
    {
        if (strcmp(unit_from, units[i]) == 0)
        {
            switch (i)
            {
                case 0:
                    factor = 1000;
                    break;
                case 1:
                    factor = 1000;
                    break;
                case 2:
                    factor = 1000;
                    break;
                case 3:
                    factor = 1000000;
                    break;
                case 4:
                    factor = 1000;
                    break;
                case 5:
                    factor = 1000;
                    break;
                case 6:
                    factor = 10;
                    break;
                case 7:
                    factor = 10;
                    break;
                case 8:
                    factor = 1000;
                    break;
                case 9:
                    factor = 60;
                    break;
                case 10:
                    factor = 60;
                    break;
            }
            break;
        }
    }

    value *= factor;
    printf("%lf %s converted to %lf %s is %lf", value, unit_from, unit_to, value * factor, unit_to);
}

int main()
{
    double value = 10;
    char *unit_from = "g";
    char *unit_to = "kg";

    convert_unit(unit_from, unit_to, value);

    return 0;
}