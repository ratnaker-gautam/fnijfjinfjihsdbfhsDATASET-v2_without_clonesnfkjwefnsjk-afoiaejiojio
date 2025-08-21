//GEMINI-pro DATASET v1.0 Category: Unit converter ; Style: beginner-friendly
#include <stdio.h>

int main() {
    // Define the unit conversion functions
    float celsius_to_fahrenheit(float celsius) {
        return (celsius * 9 / 5) + 32;
    }

    float fahrenheit_to_celsius(float fahrenheit) {
        return (fahrenheit - 32) * 5 / 9;
    }

    float miles_to_kilometers(float miles) {
        return miles * 1.60934;
    }

    float kilometers_to_miles(float kilometers) {
        return kilometers / 1.60934;
    }

    float pounds_to_kilograms(float pounds) {
        return pounds * 0.453592;
    }

    float kilograms_to_pounds(float kilograms) {
        return kilograms / 0.453592;
    }

    // Get the user's input
    float value;
    char unit_from, unit_to;
    printf("Enter the value to convert: ");
    scanf("%f", &value);
    printf("Enter the unit to convert from (C/F/M/K/P/L): ");
    scanf(" %c", &unit_from);
    printf("Enter the unit to convert to (C/F/M/K/P/L): ");
    scanf(" %c", &unit_to);

    // Convert the value
    float converted_value;
    switch (unit_from) {
        case 'C':
            if (unit_to == 'F') {
                converted_value = celsius_to_fahrenheit(value);
            } else {
                printf("Invalid conversion from Celsius to %c\n", unit_to);
                return 1;
            }
            break;
        case 'F':
            if (unit_to == 'C') {
                converted_value = fahrenheit_to_celsius(value);
            } else {
                printf("Invalid conversion from Fahrenheit to %c\n", unit_to);
                return 1;
            }
            break;
        case 'M':
            if (unit_to == 'K') {
                converted_value = miles_to_kilometers(value);
            } else {
                printf("Invalid conversion from Miles to %c\n", unit_to);
                return 1;
            }
            break;
        case 'K':
            if (unit_to == 'M') {
                converted_value = kilometers_to_miles(value);
            } else {
                printf("Invalid conversion from Kilometers to %c\n", unit_to);
                return 1;
            }
            break;
        case 'P':
            if (unit_to == 'L') {
                converted_value = pounds_to_kilograms(value);
            } else {
                printf("Invalid conversion from Pounds to %c\n", unit_to);
                return 1;
            }
            break;
        case 'L':
            if (unit_to == 'P') {
                converted_value = kilograms_to_pounds(value);
            } else {
                printf("Invalid conversion from Kilograms to %c\n", unit_to);
                return 1;
            }
            break;
        default:
            printf("Invalid unit: %c\n", unit_from);
            return 1;
    }

    // Print the result
    printf("%f %c is equal to %f %c\n", value, unit_from, converted_value, unit_to);

    return 0;
}