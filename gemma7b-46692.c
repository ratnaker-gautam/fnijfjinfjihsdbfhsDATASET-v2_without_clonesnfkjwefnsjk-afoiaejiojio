//Gemma-7B DATASET v1.0 Category: Unit converter ; Style: imaginative
#include <stdio.h>
#include <math.h>

#define PI 3.1415926535

int main()
{
    int choice;
    float value;
    char unit_from, unit_to;

    printf("Welcome to the Magical Unit Converter!\n");
    printf("Please select an option:\n");
    printf("1. Convert meters to miles\n");
    printf("2. Convert liters to gallons\n");
    printf("3. Convert kilograms to pounds\n");
    printf("4. Convert degrees Celsius to Fahrenheit\n");

    scanf("%d", &choice);

    switch (choice)
    {
        case 1:
            printf("Enter the value in meters:");
            scanf("%f", &value);
            unit_from = 'm';
            unit_to = 'mi';
            break;
        case 2:
            printf("Enter the value in liters:");
            scanf("%f", &value);
            unit_from = 'l';
            unit_to = 'gal';
            break;
        case 3:
            printf("Enter the value in kilograms:");
            scanf("%f", &value);
            unit_from = 'kg';
            unit_to = 'lb';
            break;
        case 4:
            printf("Enter the value in degrees Celsius:");
            scanf("%f", &value);
            unit_from = '°C';
            unit_to = '°F';
            break;
        default:
            printf("Invalid choice.\n");
            break;
    }

    if (choice != 4)
    {
        value *= 1000;
    }

    switch (unit_to)
    {
        case 'mi':
            value *= 1.609;
            break;
        case 'gal':
            value *= 1.05669;
            break;
        case 'lb':
            value *= 2.20462;
            break;
        case '°F':
            value = (value * 1.8) + 32;
            break;
    }

    printf("The converted value is: %.2f %s.\n", value, unit_to);

    return 0;
}