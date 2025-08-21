//Gemma-7B DATASET v1.0 Category: Unit converter ; Style: detailed
#include <stdio.h>
#include <math.h>

void unit_converter()
{
    int choice;
    float value;
    char unit_from, unit_to;

    // Display the available units
    printf("Available units:\n");
    printf("1. Length\n");
    printf("2. Mass\n");
    printf("3. Time\n");
    printf("4. Temperature\n");

    // Get the user's choice
    printf("Enter your choice: ");
    scanf("%d", &choice);

    // Get the user's value
    printf("Enter the value: ");
    scanf("%f", &value);

    // Get the user's unit of measurement from
    printf("Enter the unit of measurement from: ");
    scanf(" %c", &unit_from);

    // Get the user's unit of measurement to
    printf("Enter the unit of measurement to: ");
    scanf(" %c", &unit_to);

    // Convert the value
    switch (choice)
    {
        case 1:
            switch (unit_from)
            {
                case 'm':
                    unit_to = 'km';
                    value *= 1000;
                    break;
                case 'cm':
                    unit_to = 'km';
                    value *= 0.01;
                    break;
                case 'km':
                    unit_to = 'm';
                    value *= 1000;
                    break;
            }

            switch (unit_to)
            {
                case 'm':
                    unit_to = 'km';
                    value /= 1000;
                    break;
                case 'cm':
                    unit_to = 'km';
                    value *= 100;
                    break;
                case 'km':
                    unit_to = 'm';
                    value *= 1000;
                    break;
            }
            break;

        case 2:
            switch (unit_from)
            {
                case 'g':
                    unit_to = 'kg';
                    value *= 1000;
                    break;
                case 'kg':
                    unit_to = 'g';
                    value *= 1000;
                    break;
                case 't':
                    unit_to = 'kg';
                    value *= 1000;
                    break;
            }

            switch (unit_to)
            {
                case 'g':
                    unit_to = 'kg';
                    value /= 1000;
                    break;
                case 'kg':
                    unit_to = 'g';
                    value *= 1000;
                    break;
                case 't':
                    unit_to = 'kg';
                    value *= 1000;
                    break;
            }
            break;

        case 3:
            switch (unit_from)
            {
                case 's':
                    unit_to = 'h';
                    value *= 3600;
                    break;
                case 'min':
                    unit_to = 'h';
                    value *= 60;
                    break;
                case 'h':
                    unit_to = 's';
                    value *= 3600;
                    break;
            }

            switch (unit_to)
            {
                case 's':
                    unit_to = 'h';
                    value /= 3600;
                    break;
                case 'min':
                    unit_to = 'h';
                    value /= 60;
                    break;
                case 'h':
                    unit_to = 's';
                    value *= 3600;
                    break;
            }
            break;

        case 4:
            switch (unit_from)
            {
                case '°C':
                    unit_to = '°F';
                    value = (value * 1.8) + 32;
                    break;
                case '°F':
                    unit_to = '°C';
                    value = (value - 32) * 5 / 9;
                    break;
            }

            switch (unit_to)
            {
                case '°C':
                    unit_to = '°F';
                    value = (value - 32) * 5 / 9;
                    break;
                case '°F':
                    unit_to = '°C';
                    value = (value * 1.8) + 32;
                    break;
            }
            break;
    }

    // Print the converted value
    printf("The converted value is: %.2f %s\n", value, unit_to);
}

int main()
{
    unit_converter();

    return 0;
}