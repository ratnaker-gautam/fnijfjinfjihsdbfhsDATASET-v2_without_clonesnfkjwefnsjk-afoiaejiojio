//Gemma-7B DATASET v1.0 Category: Unit converter ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>

void main()
{
    int choice, num1, num2, unit1, unit2;

    printf("Welcome to the Unit Converter!\n");
    printf("Please select an option:\n");
    printf("1. Metric to Imperial\n");
    printf("2. Imperial to Metric\n");

    scanf("%d", &choice);

    if (choice == 1)
    {
        printf("Enter the number of units you want to convert:");
        scanf("%d", &num1);
        printf("Enter the unit you want to convert from:");
        scanf("%d", &unit1);
        printf("Enter the unit you want to convert to:");
        scanf("%d", &unit2);

        switch (unit1)
        {
            case 1:
                unit2 = 2;
                break;
            case 2:
                unit2 = 3;
                break;
            case 3:
                unit2 = 4;
                break;
            default:
                printf("Invalid unit selection.\n");
                break;
        }

        switch (unit2)
        {
            case 1:
                num2 = num1 * 2.209;
                break;
            case 2:
                num2 = num1 * 2.209 * 2;
                break;
            case 3:
                num2 = num1 * 2.209 * 3;
                break;
            default:
                printf("Invalid unit selection.\n");
                break;
        }

        printf("The converted number is: %d\n", num2);
    }
    else if (choice == 2)
    {
        printf("Enter the number of units you want to convert:");
        scanf("%d", &num1);
        printf("Enter the unit you want to convert from:");
        scanf("%d", &unit1);
        printf("Enter the unit you want to convert to:");
        scanf("%d", &unit2);

        switch (unit1)
        {
            case 1:
                unit2 = 2;
                break;
            case 2:
                unit2 = 3;
                break;
            case 3:
                unit2 = 4;
                break;
            default:
                printf("Invalid unit selection.\n");
                break;
        }

        switch (unit2)
        {
            case 1:
                num2 = num1 * 0.4536;
                break;
            case 2:
                num2 = num1 * 0.4536 * 2;
                break;
            case 3:
                num2 = num1 * 0.4536 * 3;
                break;
            default:
                printf("Invalid unit selection.\n");
                break;
        }

        printf("The converted number is: %d\n", num2);
    }
    else
    {
        printf("Invalid choice.\n");
    }

    return 0;
}