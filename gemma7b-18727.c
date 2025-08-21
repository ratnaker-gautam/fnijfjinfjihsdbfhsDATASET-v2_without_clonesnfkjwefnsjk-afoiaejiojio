//Gemma-7B DATASET v1.0 Category: Unit converter ; Style: shocked
#include <stdio.h>
#include <stdlib.h>

void main()
{
    int choice, num1, num2, unit1, unit2;

    printf("Shock me with your conversion! Choose an option:**\n");
    printf("1. Convert Fahrenheit to Celsius\n");
    printf("2. Convert Celsius to Fahrenheit\n");
    printf("3. Convert Liters to Gallons\n");
    printf("4. Convert Gallons to Liters\n");

    scanf("Enter your choice: ", &choice);

    switch (choice)
    {
        case 1:
            printf("Enter the temperature in Fahrenheit: ");
            scanf("%d", &num1);
            unit1 = 1;
            unit2 = 2;
            num2 = (num1 - 32) * 5 / 9;
            break;
        case 2:
            printf("Enter the temperature in Celsius: ");
            scanf("%d", &num1);
            unit1 = 2;
            unit2 = 1;
            num2 = (num1 * 9 / 5) + 32;
            break;
        case 3:
            printf("Enter the volume in Liters: ");
            scanf("%d", &num1);
            unit1 = 3;
            unit2 = 4;
            num2 = num1 * 1.613;
            break;
        case 4:
            printf("Enter the volume in Gallons: ");
            scanf("%d", &num1);
            unit1 = 4;
            unit2 = 3;
            num2 = num1 * 0.833;
            break;
        default:
            printf("Invalid choice. Please try again.\n");
            break;
    }

    printf("The converted temperature is: %d %s.\n", num2, unit2);
    printf("The converted volume is: %d %s.\n", num2, unit2);

    return 0;
}