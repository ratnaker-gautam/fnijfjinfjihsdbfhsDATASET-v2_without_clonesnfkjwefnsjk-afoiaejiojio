//GPT-4o-mini DATASET v1.0 Category: Temperature monitor ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>  // for sleep function
#include <time.h>    // for time functions

#define MAX_READINGS 100

// Function to simulate reading from a temperature sensor
float read_temperature() {
    // Generate a random temperature between -10 and 35 degrees Celsius
    return (float)(rand() % 460) / 10.0 - 10.0;
}

// Function to convert temperature from Celsius to Fahrenheit
float celsius_to_fahrenheit(float celsius) {
    return celsius * 9.0 / 5.0 + 32.0;
}

// Function to print the temperature in a formatted way
void print_temperature(float celsius, float fahrenheit) {
    printf("Current Temperature: %.2f°C / %.2f°F\n", celsius, fahrenheit);
}

// Function to log temperature data into a file
void log_temperature(float celsius) {
    FILE *file = fopen("temperature_log.txt", "a");
    if (file == NULL) {
        perror("Could not open log file");
        return;
    }
    time_t now = time(NULL);
    fprintf(file, "%.2f°C at %s", celsius, ctime(&now));
    fclose(file);
}

// Function to analyze temperature readings
void analyze_temperature(float temperatures[], int size) {
    float sum = 0.0;
    float max_temp = temperatures[0];
    float min_temp = temperatures[0];

    for (int i = 0; i < size; i++) {
        sum += temperatures[i];
        if (temperatures[i] > max_temp) {
            max_temp = temperatures[i];
        }
        if (temperatures[i] < min_temp) {
            min_temp = temperatures[i];
        }
    }
    float average = sum / size;
    printf("Temperature Analysis:\n");
    printf("Average Temperature: %.2f°C\n", average);
    printf("Maximum Temperature: %.2f°C\n", max_temp);
    printf("Minimum Temperature: %.2f°C\n", min_temp);
}

// Main function
int main() {
    srand(time(NULL));  // Seed the random number generator
    float temperatures[MAX_READINGS];
    int reading_count = 0;

    printf("Welcome to the Temperature Monitor!\n");
    printf("Press Ctrl+C to stop monitoring.\n");

    while (reading_count < MAX_READINGS) {
        float current_temp = read_temperature();
        temperatures[reading_count] = current_temp;
        float fahrenheit_temp = celsius_to_fahrenheit(current_temp);
        
        print_temperature(current_temp, fahrenheit_temp);
        log_temperature(current_temp);
        
        reading_count++;
        sleep(2);  // Wait for 2 seconds before the next reading
    }

    analyze_temperature(temperatures, reading_count);
    printf("Temperature monitoring session finished.\n");

    return 0;
}