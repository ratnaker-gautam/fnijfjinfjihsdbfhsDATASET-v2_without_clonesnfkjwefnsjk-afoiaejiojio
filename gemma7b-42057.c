//Gemma-7B DATASET v1.0 Category: Unit converter ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

void main()
{
    float meters, kilometers, miles, feet, inches;
    char unit_from, unit_to;

    printf("Enter the unit you want to convert from: (m/km/mi/ft/in) ");
    scanf("%c", &unit_from);

    printf("Enter the distance you want to convert: ");
    scanf("%f", &meters);

    switch (unit_from)
    {
        case 'm':
            kilometers = meters * 1000;
            miles = kilometers * 0.621371;
            feet = meters * 3.28084;
            inches = meters * 3.28084 * 12;
            break;
        case 'km':
            meters = kilometers * 1000;
            miles = kilometers * 0.621371;
            feet = meters * 3.28084;
            inches = meters * 3.28084 * 12;
            break;
        case 'mi':
            meters = miles * 1.60934;
            kilometers = miles * 1.60934 * 1000;
            feet = miles * 5280;
            inches = miles * 5280 * 12;
            break;
        case 'ft':
            meters = feet * 0.3048;
            kilometers = meters * 1000;
            miles = meters * 0.621371;
            feet = meters * 3.28084;
            inches = meters * 3.28084 * 12;
            break;
        case 'in':
            meters = inches * 0.083333;
            kilometers = meters * 1000;
            miles = meters * 0.621371;
            feet = meters * 3.28084;
            inches = meters * 3.28084 * 12;
            break;
        default:
            printf("Invalid unit.");
            break;
    }

    printf("Enter the unit you want to convert to: (m/km/mi/ft/in) ");
    scanf("%c", &unit_to);

    switch (unit_to)
    {
        case 'm':
            printf("The converted distance is: %.2f meters", meters);
            break;
        case 'km':
            printf("The converted distance is: %.2f kilometers", kilometers);
            break;
        case 'mi':
            printf("The converted distance is: %.2f miles", miles);
            break;
        case 'ft':
            printf("The converted distance is: %.2f feet", feet);
            break;
        case 'in':
            printf("The converted distance is: %.2f inches", inches);
            break;
        default:
            printf("Invalid unit.");
            break;
    }

    return 0;
}