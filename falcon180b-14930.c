//Falcon-180B DATASET v1.0 Category: Temperature Converter ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_COMMAND_LENGTH 1024

// Function to convert Celsius to Fahrenheit
double celsius_to_fahrenheit(double celsius) {
    return (celsius * 9.0 / 5.0) + 32.0;
}

// Function to convert Fahrenheit to Celsius
double fahrenheit_to_celsius(double fahrenheit) {
    return (fahrenheit - 32.0) * 5.0 / 9.0;
}

int main(int argc, char *argv[]) {
    char input_buffer[MAX_COMMAND_LENGTH];
    double celsius, fahrenheit;
    char *command_copy;
    char *token;
    int result;

    // Initialize the random number generator
    srand(time(NULL));

    // Print a welcome message to the user
    printf("Welcome to the Temperature Converter!\n\n");

    // Loop until the user enters the "quit" command
    while (1) {
        // Prompt the user for input
        printf("Enter a temperature conversion command (e.g. \"celsius_to_fahrenheit 25.0\") or type \"quit\" to exit: ");
        fgets(input_buffer, MAX_COMMAND_LENGTH, stdin);

        // Remove the newline character from the end of the input buffer
        if ((command_copy = strdup(input_buffer)) == NULL) {
            printf("Error: Unable to allocate memory.\n");
            exit(EXIT_FAILURE);
        }
        command_copy[strcspn(command_copy, "\n")] = '\0';

        // Tokenize the input buffer
        if ((token = strtok(command_copy, " ")) == NULL) {
            printf("Error: Invalid input.\n");
            free(command_copy);
            continue;
        }

        // Convert the temperature
        if (strcmp(token, "celsius_to_fahrenheit") == 0) {
            if ((result = sscanf(command_copy, "celsius_to_fahrenheit %lf", &celsius))!= 1) {
                printf("Error: Invalid input.\n");
                free(command_copy);
                continue;
            }
            fahrenheit = celsius_to_fahrenheit(celsius);
            printf("%.2lf degrees Celsius is %.2lf degrees Fahrenheit.\n", celsius, fahrenheit);
        } else if (strcmp(token, "fahrenheit_to_celsius") == 0) {
            if ((result = sscanf(command_copy, "fahrenheit_to_celsius %lf", &fahrenheit))!= 1) {
                printf("Error: Invalid input.\n");
                free(command_copy);
                continue;
            }
            celsius = fahrenheit_to_celsius(fahrenheit);
            printf("%.2lf degrees Fahrenheit is %.2lf degrees Celsius.\n", fahrenheit, celsius);
        } else if (strcmp(token, "quit") == 0) {
            printf("Goodbye!\n");
            break;
        } else {
            printf("Error: Invalid input.\n");
            free(command_copy);
            continue;
        }

        free(command_copy);
    }

    return 0;
}