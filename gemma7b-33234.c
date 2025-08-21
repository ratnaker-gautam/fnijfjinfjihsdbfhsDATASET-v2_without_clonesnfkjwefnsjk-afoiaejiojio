//Gemma-7B DATASET v1.0 Category: Unit converter ; Style: energetic
#include <stdio.h>
#include <math.h>

void main()
{
    int choice;
    float num;

    printf("Welcome to the Unit Converter!\n");
    printf("Please select an option:\n");
    printf("1. Convert meters to kilometers\n");
    printf("2. Convert liters to gallons\n");
    printf("3. Convert kilograms to pounds\n");
    printf("4. Convert degrees Celsius to Fahrenheit\n");

    scanf("%d", &choice);

    switch (choice)
    {
        case 1:
            printf("Enter the number of meters:");
            scanf("%f", &num);
            float km = num * 1000;
            printf("The number of kilometers is: %.2f\n", km);
            break;

        case 2:
            printf("Enter the number of liters:");
            scanf("%f", &num);
            float gallons = num * 1.05669;
            printf("The number of gallons is: %.2f\n", gallons);
            break;

        case 3:
            printf("Enter the number of kilograms:");
            scanf("%f", &num);
            float lbs = num * 2.20462;
            printf("The number of pounds is: %.2f\n", lbs);
            break;

        case 4:
            printf("Enter the number of degrees Celsius:");
            scanf("%f", &num);
            float fahrenheit = (num * 9/5) + 32;
            printf("The number of degrees Fahrenheit is: %.2f\n", fahrenheit);
            break;

        default:
            printf("Invalid input.\n");
    }

    return 0;
}