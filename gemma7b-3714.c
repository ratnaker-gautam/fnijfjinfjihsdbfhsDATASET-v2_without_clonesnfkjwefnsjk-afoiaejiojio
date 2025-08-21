//Gemma-7B DATASET v1.0 Category: Unit converter ; Style: sophisticated
#include <stdio.h>
#include <math.h>

// Define a macro for converting units of mass
#define UNIT_MASS_CONVERT(from, to, value) \
    value * pow(10, (from - to) * 3)

// Function to convert mass units
double convert_mass(double value, char from, char to)
{
    switch (from)
    {
        case 'g':
            return UNIT_MASS_CONVERT(from, to, value) * 1000;
        case 'kg':
            return value;
        case 't':
            return UNIT_MASS_CONVERT(from, to, value) / 1000;
        default:
            return -1;
    }
}

int main()
{
    double mass;
    char from, to;

    printf("Enter the mass value: ");
    scanf("%lf", &mass);

    printf("Enter the units of mass: ");
    scanf(" %c", &from);

    printf("Enter the desired units of mass: ");
    scanf(" %c", &to);

    double converted_mass = convert_mass(mass, from, to);

    if (converted_mass != -1)
    {
        printf("The converted mass is: %.2lf %s\n", converted_mass, to);
    }
    else
    {
        printf("Error converting units.\n");
    }

    return 0;
}