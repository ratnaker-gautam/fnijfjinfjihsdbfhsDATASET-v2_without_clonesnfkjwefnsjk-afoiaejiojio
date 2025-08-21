//GPT-4o-mini DATASET v1.0 Category: Temperature monitor ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_TEMP 100
#define MIN_TEMP -30
#define NUM_READINGS 10

// Function to generate random temperature
float generate_random_temperature() {
    return (rand() % (MAX_TEMP - MIN_TEMP + 1)) + MIN_TEMP + (rand() % 100) / 100.0;
}

// Function to display the temperature results
void display_temperature(float temperatures[], int size) {
    printf("\nTemperature Readings:\n");
    printf("----------------------\n");

    for (int i = 0; i < size; i++) {
        printf("Reading %d: %.2f °C\n", i + 1, temperatures[i]);
    }

    printf("----------------------\n");
}

// Function to find and display the highest and lowest temperatures
void display_min_max(float temperatures[], int size) {
    float max_temp = temperatures[0];
    float min_temp = temperatures[0];

    for (int i = 1; i < size; i++) {
        if (temperatures[i] > max_temp) {
            max_temp = temperatures[i];
        }
        if (temperatures[i] < min_temp) {
            min_temp = temperatures[i];
        }
    }

    printf("\nMinimum Temperature: %.2f °C\n", min_temp);
    printf("Maximum Temperature: %.2f °C\n", max_temp);
}

int main() {
    srand(time(0)); // Seed for random number generation

    float temperatures[NUM_READINGS];

    printf("Welcome to the Temperature Monitor!\n");
    printf("We will simulate %d temperature readings...\n\n", NUM_READINGS);

    // Simulate temperature readings
    for (int i = 0; i < NUM_READINGS; i++) {
        temperatures[i] = generate_random_temperature();
    }

    // Display the temperature readings
    display_temperature(temperatures, NUM_READINGS);

    // Display minimum and maximum temperatures
    display_min_max(temperatures, NUM_READINGS);

    // Give user an option to check if the temperatures are within a safe range
    float safe_min = 0.0;
    float safe_max = 35.0;
    printf("\nPress 'Enter' to check if temperatures are within the safe range (%.1f °C - %.1f °C)...", safe_min, safe_max);
    getchar();

    printf("\nChecking safe range...\n");
    for (int i = 0; i < NUM_READINGS; i++) {
        if (temperatures[i] < safe_min || temperatures[i] > safe_max) {
            printf("Warning! Reading %d: %.2f °C is outside safe range!\n", i + 1, temperatures[i]);
        } else {
            printf("Reading %d: %.2f °C is within the safe range.\n", i + 1, temperatures[i]);
        }
    }

    printf("\nThank you for using the Temperature Monitor! Stay safe and keep cool!\n");
    return 0;
}