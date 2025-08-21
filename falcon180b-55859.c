//Falcon-180B DATASET v1.0 Category: Temperature Converter ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Function to convert Celsius to Fahrenheit
float celsius_to_fahrenheit(float celsius) {
    return (celsius * 1.8) + 32;
}

// Function to convert Fahrenheit to Celsius
float fahrenheit_to_celsius(float fahrenheit) {
    return (fahrenheit - 32) / 1.8;
}

// Function to get user input
int get_input(char *prompt) {
    printf("%s", prompt);
    fflush(stdout);
    char input[100];
    fgets(input, 100, stdin);
    return atoi(input);
}

int main() {
    int choice;
    float temperature;

    // Initialize srand for random colors
    srand(time(NULL));

    // Print menu
    printf("Temperature Converter\n");
    printf("1. Celsius to Fahrenheit\n");
    printf("2. Fahrenheit to Celsius\n");
    printf("3. Exit\n");

    // Get user choice
    choice = get_input("Enter your choice: ");

    // Perform temperature conversion
    switch (choice) {
        case 1:
            // Celsius to Fahrenheit
            temperature = get_input("Enter temperature in Celsius: ");
            printf("%.2f°C is %.2f°F\n", temperature, celsius_to_fahrenheit(temperature));
            break;
        case 2:
            // Fahrenheit to Celsius
            temperature = get_input("Enter temperature in Fahrenheit: ");
            printf("%.2f°F is %.2f°C\n", temperature, fahrenheit_to_celsius(temperature));
            break;
        case 3:
            // Exit
            printf("Exiting program...\n");
            break;
        default:
            // Invalid choice
            printf("Invalid choice!\n");
            break;
    }

    return 0;
}