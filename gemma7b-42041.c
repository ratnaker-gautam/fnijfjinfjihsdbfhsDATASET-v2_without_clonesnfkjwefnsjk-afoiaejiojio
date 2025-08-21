//Gemma-7B DATASET v1.0 Category: Unit converter ; Style: enthusiastic
#include <stdio.h>
#include <math.h>

void main()
{
    int unit_from, unit_to, value;
    float converted_value;

    printf("Welcome to the Unit Converter!\n");
    printf("Please select the unit you want to convert from:\n");
    printf("1. Liter to Gallons\n");
    printf("2. Kilograms to Pounds\n");
    printf("3. Meters to Feet\n");
    printf("4. Seconds to Minutes\n");

    scanf("%d", &unit_from);

    printf("Please select the unit you want to convert to:\n");
    printf("1. Liter to Gallons\n");
    printf("2. Kilograms to Pounds\n");
    printf("3. Meters to Feet\n");
    printf("4. Seconds to Minutes\n");

    scanf("%d", &unit_to);

    printf("Please enter the value you want to convert:");
    scanf("%d", &value);

    switch (unit_from)
    {
        case 1:
            converted_value = value * 1.05669;
            break;
        case 2:
            converted_value = value * 2.20462;
            break;
        case 3:
            converted_value = value * 3.28084;
            break;
        case 4:
            converted_value = value * 60;
            break;
    }

    switch (unit_to)
    {
        case 1:
            converted_value = value * 0.946351;
            break;
        case 2:
            converted_value = value * 0.453592;
            break;
        case 3:
            converted_value = value * 0.328084;
            break;
        case 4:
            converted_value = value * 0.0166666;
            break;
    }

    printf("The converted value is: %.2f", converted_value);

    return 0;
}