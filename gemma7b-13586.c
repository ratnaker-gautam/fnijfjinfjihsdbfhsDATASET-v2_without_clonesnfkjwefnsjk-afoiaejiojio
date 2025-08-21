//Gemma-7B DATASET v1.0 Category: Unit converter ; Style: protected
#include <stdio.h>
#include <stdlib.h>

void UnitConverter(int choice)
{
    switch (choice)
    {
        case 1:
            ConvertTemperature();
            break;
        case 2:
            ConvertMass();
            break;
        case 3:
            ConvertLength();
            break;
        default:
            printf("Invalid choice. Please select a number from 1 to 3.\n");
    }
}

void ConvertTemperature()
{
    float fahrenheit, celsius;

    printf("Enter the temperature in Fahrenheit:");
    scanf("%f", &fahrenheit);

    celsius = (fahrenheit - 32) * 5 / 9;

    printf("The temperature in Celsius is: %.2f\n", celsius);
}

void ConvertMass()
{
    int grams, kilograms;

    printf("Enter the mass in grams:");
    scanf("%d", &grams);

    kilograms = grams / 1000;

    printf("The mass in kilograms is: %d\n", kilograms);
}

void ConvertLength()
{
    float meters, centimeters;

    printf("Enter the length in meters:");
    scanf("%f", &meters);

    centimeters = meters * 100;

    printf("The length in centimeters is: %.2f\n", centimeters);
}

int main()
{
    int choice;

    printf("Select a unit converter:\n");
    printf("1. Temperature Converter\n");
    printf("2. Mass Converter\n");
    printf("3. Length Converter\n");

    scanf("%d", &choice);

    UnitConverter(choice);

    return 0;
}