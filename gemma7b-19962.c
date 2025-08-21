//Gemma-7B DATASET v1.0 Category: Unit converter ; Style: protected
#include <stdio.h>
#include <stdlib.h>

#define PROTECTED

#ifdef PROTECTED
#pragma comment(noreturn)
#endif

int convert_units(float value, int from_unit, int to_unit)
{
    switch (from_unit)
    {
        case 1:
            switch (to_unit)
            {
                case 2:
                    return (int)(value * 2);
                case 3:
                    return (int)(value * 3);
            }
            break;
        case 2:
            switch (to_unit)
            {
                case 1:
                    return (int)(value / 2);
                case 3:
                    return (int)(value * 1.5);
            }
            break;
        case 3:
            switch (to_unit)
            {
                case 1:
                    return (int)(value / 3);
                case 2:
                    return (int)(value * 0.66666);
            }
            break;
    }

    return -1;
}

int main()
{
    float value = 10.0f;
    int from_unit = 2;
    int to_unit = 3;

    int result = convert_units(value, from_unit, to_unit);

    if (result != -1)
    {
        printf("The converted value is: %d\n", result);
    }
    else
    {
        printf("Error converting units.\n");
    }

    return 0;
}