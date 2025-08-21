//Gemma-7B DATASET v1.0 Category: Unit converter ; Style: grateful
#include <stdio.h>
#include <math.h>

void main()
{
    float number;
    char unit_from, unit_to;

    printf("Enter a number: ");
    scanf("%f", &number);

    printf("Enter the unit you want to convert from (kg, g, lb, t): ");
    scanf(" %c", &unit_from);

    printf("Enter the unit you want to convert to (kg, g, lb, t): ");
    scanf(" %c", &unit_to);

    switch (unit_from)
    {
        case 'k':
            switch (unit_to)
            {
                case 'g':
                    printf("%f kilograms is equal to %f grams.", number, number * 1000);
                    break;
                case 'lb':
                    printf("%f kilograms is equal to %f pounds.", number, number * 2.20462);
                    break;
                case 't':
                    printf("%f kilograms is equal to %f tons.", number, number * 0.001) ;
                    break;
            }
            break;
        case 'g':
            switch (unit_to)
            {
                case 'k':
                    printf("%f grams is equal to %f kilograms.", number, number / 1000);
                    break;
                case 'lb':
                    printf("%f grams is equal to %f pounds.", number, number * 0.0022046) ;
                    break;
                case 't':
                    printf("%f grams is equal to %f tons.", number, number * 0.001) ;
                    break;
            }
            break;
        case 'lb':
            switch (unit_to)
            {
                case 'k':
                    printf("%f pounds is equal to %f kilograms.", number, number * 0.45359) ;
                    break;
                case 'g':
                    printf("%f pounds is equal to %f grams.", number, number * 453.59) ;
                    break;
                case 't':
                    printf("%f pounds is equal to %f tons.", number, number * 0.001) ;
                    break;
            }
            break;
        case 't':
            switch (unit_to)
            {
                case 'k':
                    printf("%f tons is equal to %f kilograms.", number, number * 1000) ;
                    break;
                case 'g':
                    printf("%f tons is equal to %f grams.", number, number * 1000000) ;
                    break;
                case 'lb':
                    printf("%f tons is equal to %f pounds.", number, number * 2204.62) ;
                    break;
            }
            break;
    }

    return 0;
}