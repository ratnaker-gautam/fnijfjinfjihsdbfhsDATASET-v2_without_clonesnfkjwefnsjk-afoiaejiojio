//Gemma-7B DATASET v1.0 Category: Unit converter ; Style: Cryptic
#include <stdio.h>
#include <math.h>

#define PI 3.14159

void crypt_unit_converter(double value, int from_unit, int to_unit)
{
    switch (from_unit)
    {
        case 0:
            switch (to_unit)
            {
                case 0:
                    printf("%f", value);
                    break;
                case 1:
                    printf("%f", value * 1000);
                    break;
                case 2:
                    printf("%f", value * 1000000);
                    break;
            }
            break;
        case 1:
            switch (to_unit)
            {
                case 0:
                    printf("%f", value / 1000);
                    break;
                case 1:
                    printf("%f", value);
                    break;
                case 2:
                    printf("%f", value * 1000);
                    break;
            }
            break;
        case 2:
            switch (to_unit)
            {
                case 0:
                    printf("%f", value / 1000000);
                    break;
                case 1:
                    printf("%f", value / 1000);
                    break;
                case 2:
                    printf("%f", value);
                    break;
            }
            break;
    }
}

int main()
{
    crypt_unit_converter(20, 1, 0);
    return 0;
}