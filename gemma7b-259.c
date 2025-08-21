//Gemma-7B DATASET v1.0 Category: Unit converter ; Style: enthusiastic
#include <stdio.h>
#include <math.h>

void main()
{
    float num;
    int unit_from, unit_to;

    printf("Enter the number: ");
    scanf("%f", &num);

    printf("Enter the unit you are converting FROM: ");
    scanf("%d", &unit_from);

    printf("Enter the unit you are converting TO: ");
    scanf("%d", &unit_to);

    switch (unit_from)
    {
        case 1:
            switch (unit_to)
            {
                case 2:
                    printf("The converted number is: %.2f", num * 2);
                    break;
                case 3:
                    printf("The converted number is: %.2f", num * 3);
                    break;
                case 4:
                    printf("The converted number is: %.2f", num * 4);
                    break;
                case 5:
                    printf("The converted number is: %.2f", num * 5);
                    break;
            }
            break;
        case 2:
            switch (unit_to)
            {
                case 1:
                    printf("The converted number is: %.2f", num / 2);
                    break;
                case 3:
                    printf("The converted number is: %.2f", num * 1.5);
                    break;
                case 4:
                    printf("The converted number is: %.2f", num * 2);
                    break;
                case 5:
                    printf("The converted number is: %.2f", num * 2.5);
                    break;
            }
            break;
        case 3:
            switch (unit_to)
            {
                case 1:
                    printf("The converted number is: %.2f", num / 3);
                    break;
                case 2:
                    printf("The converted number is: %.2f", num * 0.66666);
                    break;
                case 4:
                    printf("The converted number is: %.2f", num * 1.33333);
                    break;
                case 5:
                    printf("The converted number is: %.2f", num * 2);
                    break;
            }
            break;
        case 4:
            switch (unit_to)
            {
                case 1:
                    printf("The converted number is: %.2f", num / 4);
                    break;
                case 2:
                    printf("The converted number is: %.2f", num * 0.5);
                    break;
                case 3:
                    printf("The converted number is: %.2f", num * 1.25);
                    break;
                case 5:
                    printf("The converted number is: %.2f", num * 2.5);
                    break;
            }
            break;
        case 5:
            switch (unit_to)
            {
                case 1:
                    printf("The converted number is: %.2f", num / 5);
                    break;
                case 2:
                    printf("The converted number is: %.2f", num * 0.2);
                    break;
                case 3:
                    printf("The converted number is: %.2f", num * 0.4);
                    break;
                case 4:
                    printf("The converted number is: %.2f", num * 0.8);
                    break;
            }
            break;
    }

    return 0;
}