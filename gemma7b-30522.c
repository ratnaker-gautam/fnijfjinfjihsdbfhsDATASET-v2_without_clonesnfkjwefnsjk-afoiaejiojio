//Gemma-7B DATASET v1.0 Category: Unit converter ; Style: funny
#include <stdio.h>
#include <stdlib.h>

void convert_units(int num, char from, char to)
{
    switch (from)
    {
        case 'm':
            switch (to)
            {
                case 'kg':
                    num *= 1000;
                    break;
                case 'g':
                    num *= 1000;
                    break;
                case 't':
                    num *= 1000000;
                    break;
            }
            break;
        case 'kg':
            switch (to)
            {
                case 'm':
                    num /= 1000;
                    break;
                case 'g':
                    num *= 1000;
                    break;
                case 't':
                    num *= 1000000;
                    break;
            }
            break;
        case 'g':
            switch (to)
            {
                case 'm':
                    num /= 1000;
                    break;
                case 'kg':
                    num /= 1000;
                    break;
                case 't':
                    num *= 1000000;
                    break;
            }
            break;
        case 't':
            switch (to)
            {
                case 'm':
                    num /= 1000000;
                    break;
                case 'kg':
                    num /= 1000000;
                    break;
                case 'g':
                    num *= 1000000;
                    break;
            }
            break;
    }

    printf("%d %s converted to %d %s is %d.\n", num, from, to, num, from);
}

int main()
{
    convert_units(10, 'm', 'kg');
    convert_units(20, 'kg', 'g');
    convert_units(30, 'g', 't');
    convert_units(40, 't', 'm');

    return 0;
}