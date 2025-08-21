//GPT-4o-mini DATASET v1.0 Category: Temperature monitor ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_READINGS 100
#define LOW_TEMP_THRESHOLD 15.0
#define HIGH_TEMP_THRESHOLD 30.0

// Function to generate a random temperature
double generate_random_temperature() {
    // Create a random floating-point number between -10.0 to 40.0
    return ((double)rand() / RAND_MAX) * 50.0 - 10.0;
}

// Function to categorize temperature ranges
const char* categorize_temperature(double temperature) {
    if (temperature < LOW_TEMP_THRESHOLD) {
        return "LowTemperature";
    } else if (temperature > HIGH_TEMP_THRESHOLD) {
        return "HighTemperature";
    } else {
        return "NormalTemperature";
    }
}

// Function to log temperature to a file
void log_temperature_to_file(FILE *file, double temperature) {
    if (file == NULL) {
        fprintf(stderr, "Could not open file to log temperature.\n");
        exit(EXIT_FAILURE);
    }
    const char* category = categorize_temperature(temperature);
    fprintf(file, "Temperature: %.2f°C - Category: %s\n", temperature, category);
}

// Function to display summary statistics
void display_summary_statistics(double temperatures[], int count) {
    double sum = 0.0;
    double min = temperatures[0];
    double max = temperatures[0];
    
    for (int i = 0; i < count; i++) {
        sum += temperatures[i];
        if (temperatures[i] < min) {
            min = temperatures[i];
        }
        if (temperatures[i] > max) {
            max = temperatures[i];
        }
    }
    
    double average = sum / count;
    printf("Summary Statistics:\n");
    printf("Average Temperature: %.2f°C\n", average);
    printf("Minimum Temperature: %.2f°C\n", min);
    printf("Maximum Temperature: %.2f°C\n", max);
    
    // Detailed categorization of temperature readings
    int low_count = 0, normal_count = 0, high_count = 0;
    for (int i = 0; i < count; i++) {
        if (temperatures[i] < LOW_TEMP_THRESHOLD) {
            low_count++;
        } else if (temperatures[i] > HIGH_TEMP_THRESHOLD) {
            high_count++;
        } else {
            normal_count++;
        }
    }
    printf("Low Temperature Readings: %d\n", low_count);
    printf("Normal Temperature Readings: %d\n", normal_count);
    printf("High Temperature Readings: %d\n", high_count);
}

int main() {
    srand(time(NULL));  // Initialize random seed
    double temperatures[MAX_READINGS];
    int count = 0;

    FILE *log_file = fopen("temperature_log.txt", "w");
    if (log_file == NULL) {
        fprintf(stderr, "Error opening log file.\n");
        return EXIT_FAILURE;
    }

    // Collect and log temperature readings
    printf("Temperature Monitoring Program\n");
    printf("Press Ctrl+C to stop...\n");

    while (count < MAX_READINGS) {
        temperatures[count] = generate_random_temperature();
        log_temperature_to_file(log_file, temperatures[count]);
        count++;
        // Simulating 1-second delay for readings
        sleep(1);
    }

    fclose(log_file);
    
    // Display summary statistics
    display_summary_statistics(temperatures, count);

    return EXIT_SUCCESS;
}