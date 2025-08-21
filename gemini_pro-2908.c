//GEMINI-pro DATASET v1.0 Category: Unit converter ; Style: accurate
#include <stdio.h>
#include <stdlib.h>

int main() {
    // Declare a function to convert from feet to meters
    float feet_to_meters(float feet) {
        return feet * 0.3048;
    }

    // Declare a function to convert from meters to feet
    float meters_to_feet(float meters) {
        return meters * 3.28084;
    }

    // Declare a function to convert from pounds to kilograms
    float pounds_to_kilograms(float pounds) {
        return pounds * 0.453592;
    }

    // Declare a function to convert from kilograms to pounds
    float kilograms_to_pounds(float kilograms) {
        return kilograms * 2.20462;
    }

    // Declare a function to convert from Fahrenheit to Celsius
    float fahrenheit_to_celsius(float fahrenheit) {
        return (fahrenheit - 32) * 5 / 9;
    }

    // Declare a function to convert from Celsius to Fahrenheit
    float celsius_to_fahrenheit(float celsius) {
        return (celsius * 9 / 5) + 32;
    }

    // Get the user's choice of conversion type
    printf("Enter the type of conversion you want to perform:\n");
    printf("1. Feet to meters\n");
    printf("2. Meters to feet\n");
    printf("3. Pounds to kilograms\n");
    printf("4. Kilograms to pounds\n");
    printf("5. Fahrenheit to Celsius\n");
    printf("6. Celsius to Fahrenheit\n");
    int choice;
    scanf("%d", &choice);

    // Get the user's input value
    printf("Enter the value you want to convert:\n");
    float value;
    scanf("%f", &value);

    // Perform the conversion based on the user's choice
    float result;
    switch (choice) {
        case 1:
            result = feet_to_meters(value);
            break;
        case 2:
            result = meters_to_feet(value);
            break;
        case 3:
            result = pounds_to_kilograms(value);
            break;
        case 4:
            result = kilograms_to_pounds(value);
            break;
        case 5:
            result = fahrenheit_to_celsius(value);
            break;
        case 6:
            result = celsius_to_fahrenheit(value);
            break;
        default:
            printf("Invalid choice!\n");
            return 1;
    }

    // Print the result to the console
    printf("The converted value is: %f\n", result);

    return 0;
}