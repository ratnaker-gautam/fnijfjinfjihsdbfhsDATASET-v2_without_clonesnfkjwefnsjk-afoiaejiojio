//Gemma-7B DATASET v1.0 Category: Syntax parsing ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>

int main()
{
    int x = 5, y = 10, z = 15;

    switch (x)
    {
        case 5:
            printf("The value of x is 5\n");
            break;
        case 10:
            printf("The value of x is 10\n");
            break;
        case 15:
            printf("The value of x is 15\n");
            break;
        default:
            printf("The value of x is not found\n");
    }

    switch (y)
    {
        case 10:
            printf("The value of y is 10\n");
            break;
        case 15:
            printf("The value of y is 15\n");
            break;
        case 20:
            printf("The value of y is 20\n");
            break;
        default:
            printf("The value of y is not found\n");
    }

    switch (z)
    {
        case 15:
            printf("The value of z is 15\n");
            break;
        case 20:
            printf("The value of z is 20\n");
            break;
        case 25:
            printf("The value of z is 25\n");
            break;
        default:
            printf("The value of z is not found\n");
    }

    return 0;
}