//Gemma-7B DATASET v1.0 Category: Unit converter ; Style: thoughtful
#include <stdio.h>
#include <math.h>

#define PI 3.14159

int main()
{
    int choice;
    float value;
    char unit_from, unit_to;

    printf("Enter 1 for conversion of area, 2 for conversion of volume, or 3 for conversion of mass:\n");
    scanf("%d", &choice);

    switch (choice)
    {
        case 1:
            printf("Enter the value: ");
            scanf("%f", &value);
            printf("Enter the unit you want to convert from: (sq cm, sq m, sq km) ");
            scanf(" %c", &unit_from);
            printf("Enter the unit you want to convert to: (sq cm, sq m, sq km) ");
            scanf(" %c", &unit_to);

            float area = value * pow(10, unit_from - 'c') * pow(10, unit_to - 'c') * PI / 4;

            printf("The converted area is: %.2f %s\n", area, unit_to);

            break;
        case 2:
            printf("Enter the value: ");
            scanf("%f", &value);
            printf("Enter the unit you want to convert from: (L, m^3) ");
            scanf(" %c", &unit_from);
            printf("Enter the unit you want to convert to: (L, m^3) ");
            scanf(" %c", &unit_to);

            float volume = value * pow(10, unit_from - 'l') * pow(10, unit_to - 'l') * PI / 6;

            printf("The converted volume is: %.2f %s\n", volume, unit_to);

            break;
        case 3:
            printf("Enter the value: ");
            scanf("%f", &value);
            printf("Enter the unit you want to convert from: (g, kg) ");
            scanf(" %c", &unit_from);
            printf("Enter the unit you want to convert to: (g, kg) ");
            scanf(" %c", &unit_to);

            float mass = value * pow(10, unit_from - 'g') * pow(10, unit_to - 'g') / 1000;

            printf("The converted mass is: %.2f %s\n", mass, unit_to);

            break;
        default:
            printf("Invalid choice\n");
    }

    return 0;
}