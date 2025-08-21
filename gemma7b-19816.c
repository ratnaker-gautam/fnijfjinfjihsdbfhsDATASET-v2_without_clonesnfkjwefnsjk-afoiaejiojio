//Gemma-7B DATASET v1.0 Category: Unit converter ; Style: shocked
#include <stdio.h>
#include <math.h>

void main()
{
    float number;
    int unit_from, unit_to;

    printf("Enter a number: ");
    scanf("%f", &number);

    printf("Enter the unit you want to convert from (kg, g, lb, t): ");
    scanf("%d", &unit_from);

    printf("Enter the unit you want to convert to (kg, g, lb, t): ");
    scanf("%d", &unit_to);

    switch (unit_from)
    {
        case 1:
            switch (unit_to)
            {
                case 1:
                    printf("The number of kilograms is: %.2f\n", number);
                    break;
                case 2:
                    printf("The number of grams is: %.2f\n", number * 1000);
                    break;
                case 3:
                    printf("The number of pounds is: %.2f\n", number * 2.2046);
                    break;
                case 4:
                    printf("The number of tons is: %.2f\n", number * 0.001163);
                    break;
            }
            break;
        case 2:
            switch (unit_to)
            {
                case 1:
                    printf("The number of kilograms is: %.2f\n", number / 1000);
                    break;
                case 2:
                    printf("The number of grams is: %.2f\n", number);
                    break;
                case 3:
                    printf("The number of pounds is: %.2f\n", number * 2.2046 / 1000);
                    break;
                case 4:
                    printf("The number of tons is: %.2f\n", number * 0.001163 / 1000);
                    break;
            }
            break;
        case 3:
            switch (unit_to)
            {
                case 1:
                    printf("The number of kilograms is: %.2f\n", number * 0.45359);
                    break;
                case 2:
                    printf("The number of grams is: %.2f\n", number * 0.45359 * 1000);
                    break;
                case 3:
                    printf("The number of pounds is: %.2f\n", number);
                    break;
                case 4:
                    printf("The number of tons is: %.2f\n", number * 0.001163);
                    break;
            }
            break;
        case 4:
            switch (unit_to)
            {
                case 1:
                    printf("The number of kilograms is: %.2f\n", number * 1000);
                    break;
                case 2:
                    printf("The number of grams is: %.2f\n", number * 1000 * 1000);
                    break;
                case 3:
                    printf("The number of pounds is: %.2f\n", number * 2.2046 * 1000);
                    break;
                case 4:
                    printf("The number of tons is: %.2f\n", number);
                    break;
            }
            break;
    }

    return 0;
}