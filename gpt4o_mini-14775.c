//GPT-4o-mini DATASET v1.0 Category: Temperature Converter ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <unistd.h>

#define BUFFER_SIZE 100

// Function declarations
void* getInput(void* arg);
void* convertTemperature(void* arg);
void displayMenu();
double celsiusToFahrenheit(double celsius);
double fahrenheitToCelsius(double fahrenheit);

// Structure to hold temperature data
typedef struct {
    char input[BUFFER_SIZE];
    double result;
} TempData;

int main() {
    pthread_t inputThread, convertThread;
    TempData tempData;

    // Initialize input data
    memset(&tempData, 0, sizeof(tempData));

    // Create threads for input and conversion
    pthread_create(&inputThread, NULL, getInput, (void*)&tempData);
    pthread_create(&convertThread, NULL, convertTemperature, (void*)&tempData);

    // Wait for threads to finish
    pthread_join(inputThread, NULL);
    pthread_join(convertThread, NULL);

    return 0;
}

// Thread function to get user input
void* getInput(void* arg) {
    TempData* data = (TempData*)arg;

    while (1) {
        displayMenu();
        printf("Enter temperature (e.g., 25C or 77F, type 'exit' to quit): ");
        fgets(data->input, BUFFER_SIZE, stdin);

        // Remove newline character from input
        data->input[strcspn(data->input, "\n")] = 0;

        if (strcmp(data->input, "exit") == 0) {
            printf("Exiting the temperature converter. Goodbye!\n");
            break;
        }
    }
    return NULL;
}

// Thread function to convert temperature
void* convertTemperature(void* arg) {
    TempData* data = (TempData*)arg;

    while (1) {
        // Check if input is not empty
        if (strlen(data->input) != 0) {
            char unit = data->input[strlen(data->input) - 1];
            double value = atof(data->input);

            // Determine the conversion based on units
            if (unit == 'C' || unit == 'c') {
                // Convert from Celsius to Fahrenheit
                value = celsiusToFahrenheit(value);
                printf("Converted: %.2fF\n", value);
            } else if (unit == 'F' || unit == 'f') {
                // Convert from Fahrenheit to Celsius
                value = fahrenheitToCelsius(value);
                printf("Converted: %.2fC\n", value);
            } else {
                printf("Invalid input format. Please enter in format like 25C or 77F.\n");
            }

            // Clear input buffer after processing
            memset(data->input, 0, BUFFER_SIZE);
        }

        // Sleep briefly to allow other threads to execute
        usleep(100000); // Sleep for 100 milliseconds
    }
    return NULL;
}

// Function to display the menu
void displayMenu() {
    printf("\n=== Temperature Converter ===\n");
    printf("1. Convert Celsius to Fahrenheit\n");
    printf("2. Convert Fahrenheit to Celsius\n");
    printf("=============================\n");
}

// Function to convert Celsius to Fahrenheit
double celsiusToFahrenheit(double celsius) {
    return (celsius * 9.0/5.0) + 32.0;
}

// Function to convert Fahrenheit to Celsius
double fahrenheitToCelsius(double fahrenheit) {
    return (fahrenheit - 32.0) * 5.0/9.0;
}