//Gemma-7B DATASET v1.0 Category: Unit converter ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>

void main()
{
    int num1, num2, unit1, unit2, factor, result, i;

    printf("Enter the number of units you want to convert:");
    scanf("%d", &num1);

    printf("Enter the units you want to convert from:");
    scanf("%d", &unit1);

    printf("Enter the units you want to convert to:");
    scanf("%d", &unit2);

    switch (unit1)
    {
        case 1:
            factor = 1000;
            break;
        case 2:
            factor = 100;
            break;
        case 3:
            factor = 10;
            break;
        case 4:
            factor = 1;
            break;
    }

    switch (unit2)
    {
        case 1:
            result = num1 * factor;
            break;
        case 2:
            result = num1 * factor / 1000;
            break;
        case 3:
            result = num1 * factor / 100;
            break;
        case 4:
            result = num1 * factor / 1000;
            break;
    }

    printf("The result is: %d", result);
    printf("\n");

    for (i = 0; i < num1; i++)
    {
        printf("%c", '*');
    }

    printf("\n");

    for (i = 0; i < result; i++)
    {
        printf("%c", '*');
    }

    printf("\n");

    printf("The number of stars is: %d", result);
    printf("\n");

    return 0;
}