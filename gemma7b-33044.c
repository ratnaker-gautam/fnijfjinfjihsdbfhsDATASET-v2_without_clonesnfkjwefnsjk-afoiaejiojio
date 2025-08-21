//Gemma-7B DATASET v1.0 Category: Unit converter ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

int main()
{
    int choice;
    float number;
    char unit_from, unit_to;

    printf("Enter your choice:\n");
    printf("1. Convert meters to kilometers\n");
    printf("2. Convert liters to gallons\n");
    printf("3. Convert degrees Celsius to Fahrenheit\n");
    scanf("%d", &choice);

    switch (choice)
    {
        case 1:
            printf("Enter the number of meters:");
            scanf("%f", &number);
            unit_from = 'm';
            unit_to = 'km';
            break;
        case 2:
            printf("Enter the number of liters:");
            scanf("%f", &number);
            unit_from = 'L';
            unit_to = 'gal';
            break;
        case 3:
            printf("Enter the number of degrees Celsius:");
            scanf("%f", &number);
            unit_from = '°C';
            unit_to = '°F';
            break;
        default:
            printf("Invalid choice.\n");
            return 1;
    }

    switch (unit_from)
    {
        case 'm':
            number *= 1000;
            break;
        case 'L':
            number *= 1.05669;
            break;
        case '°C':
            number = (number * 1.8) + 32;
            break;
    }

    printf("The converted number is: %.2f %s.\n", number, unit_to);

    return 0;
}