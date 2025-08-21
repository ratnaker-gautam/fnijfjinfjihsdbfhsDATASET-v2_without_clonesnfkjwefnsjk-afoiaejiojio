//GEMINI-pro DATASET v1.0 Category: Temperature Converter ; Style: dynamic
#include <stdio.h>

int main() {
    // Define the temperature conversion functions
    double fahrenheit_to_celsius(double fahrenheit) {
        return (fahrenheit - 32) * 5 / 9;
    }

    double celsius_to_fahrenheit(double celsius) {
        return (celsius * 9 / 5) + 32;
    }

    // Define the temperature input and output functions
    double get_temperature(char* unit) {
        double temperature;
        printf("Enter the temperature in %s: ", unit);
        scanf("%lf", &temperature);
        return temperature;
    }

    void print_temperature(char* unit, double temperature) {
        printf("The temperature in %s is: %.2f\n", unit, temperature);
    }

    // Define the main temperature conversion loop
    char choice;
    do {
        // Get the temperature input
        char unit = 'F';
        double temperature = get_temperature(&unit);

        // Convert the temperature
        if (unit == 'F') {
            temperature = fahrenheit_to_celsius(temperature);
            unit = 'C';
        } else if (unit == 'C') {
            temperature = celsius_to_fahrenheit(temperature);
            unit = 'F';
        }

        // Print the temperature
        print_temperature(&unit, temperature);

        // Prompt the user to continue
        printf("Do you want to continue (Y/N)? ");
        scanf(" %c", &choice);
    } while (choice == 'Y' || choice == 'y');

    return 0;
}