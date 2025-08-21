//Gemma-7B DATASET v1.0 Category: Error handling ; Style: energetic
#include <stdio.h>
#include <stdlib.h>

int main()
{
    int a = 5;
    int b = 0;

    printf("Hello, world!\n");

    if (b == 0)
    {
        printf("b is zero!\n");
    }
    else
    {
        printf("b is not zero!\n");
    }

    if (a > 5)
    {
        printf("a is greater than 5!\n");
    }
    else
    {
        printf("a is less than or equal to 5!\n");
    }

    switch (a)
    {
        case 5:
            printf("a is 5!\n");
            break;
        case 6:
            printf("a is 6!\n");
            break;
        default:
            printf("a is not 5 or 6!\n");
            break;
    }

    if (b)
    {
        printf("b is not zero!\n");
    }
    else
    {
        printf("b is zero!\n");
    }

    return 0;
}