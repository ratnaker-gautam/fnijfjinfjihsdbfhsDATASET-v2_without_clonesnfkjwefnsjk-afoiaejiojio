//GEMINI-pro DATASET v1.0 Category: Temperature monitor ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>
#include <unistd.h>

// Define the precision of the temperature readings
#define PRECISION 0.01

// Define the interval between temperature readings
#define INTERVAL 1

// Define the maximum and minimum temperature thresholds
#define MAX_TEMP 30.0
#define MIN_TEMP 10.0

// Define the number of temperature readings to store
#define NUM_READINGS 100

// Define the file name to store the temperature readings
#define TEMP_FILE "temperature.txt"

// Function to read the temperature from the sensor
double read_temperature() {
    // Generate a random temperature value between MIN_TEMP and MAX_TEMP
    double temperature = (double)rand() / RAND_MAX * (MAX_TEMP - MIN_TEMP) + MIN_TEMP;

    // Round the temperature value to the specified precision
    temperature = round(temperature * PRECISION) / PRECISION;

    return temperature;
}

// Function to log the temperature reading to a file
void log_temperature(double temperature) {
    // Open the temperature file for appending
    FILE *fp = fopen(TEMP_FILE, "a");

    // If the file could not be opened, print an error message and exit
    if (fp == NULL) {
        fprintf(stderr, "Error opening file %s\n", TEMP_FILE);
        exit(EXIT_FAILURE);
    }

    // Get the current time and date
    time_t t = time(NULL);
    struct tm *tm = localtime(&t);

    // Format the temperature reading and the current time and date
    char buffer[100];
    strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", tm);
    sprintf(buffer, "%s: %.2f\n", buffer, temperature);

    // Write the temperature reading to the file
    fputs(buffer, fp);

    // Close the file
    fclose(fp);
}

int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Create an array to store the temperature readings
    double temperatures[NUM_READINGS];

    // Read the temperature NUM_READINGS times
    for (int i = 0; i < NUM_READINGS; i++) {
        // Read the temperature from the sensor
        double temperature = read_temperature();

        // Log the temperature reading to a file
        log_temperature(temperature);

        // Store the temperature reading in the array
        temperatures[i] = temperature;
    }

    // Print the temperature readings to the console
    printf("Temperature readings:\n");
    for (int i = 0; i < NUM_READINGS; i++) {
        printf("%.2f\n", temperatures[i]);
    }

    // Calculate the average temperature
    double average_temperature = 0;
    for (int i = 0; i < NUM_READINGS; i++) {
        average_temperature += temperatures[i];
    }
    average_temperature /= NUM_READINGS;

    // Print the average temperature to the console
    printf("Average temperature: %.2f\n", average_temperature);

    // Check if the average temperature is above or below the thresholds
    if (average_temperature > MAX_TEMP) {
        printf("Warning: Average temperature is above the maximum threshold!\n");
    } else if (average_temperature < MIN_TEMP) {
        printf("Warning: Average temperature is below the minimum threshold!\n");
    }

    return 0;
}