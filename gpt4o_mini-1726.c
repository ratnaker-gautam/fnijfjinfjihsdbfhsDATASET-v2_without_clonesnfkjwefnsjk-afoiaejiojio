//GPT-4o-mini DATASET v1.0 Category: Temperature monitor ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_READINGS 100 // Maximum temperature readings
#define LOG_FILE "temperature_log.txt" // Log file name

// Function to generate a random temperature reading
float generate_random_temperature(float min, float max) {
    return min + (rand() / (RAND_MAX / (max - min)));
}

// Function to calculate the average temperature from readings
float calculate_average_temperature(float readings[], int count) {
    float sum = 0.0;
    for (int i = 0; i < count; i++) {
        sum += readings[i];
    }
    return (count > 0) ? (sum / count) : 0.0;
}

// Function to log temperature readings to a file
void log_temperature_readings(float readings[], int count) {
    FILE *file = fopen(LOG_FILE, "a");
    if (file == NULL) {
        perror("Could not open log file");
        exit(EXIT_FAILURE);
    }
    fprintf(file, "Temperature Readings:\n");
    for (int i = 0; i < count; i++) {
        fprintf(file, "Reading %d: %.2f °C\n", i + 1, readings[i]);
    }
    fclose(file);
}

// Function to display temperature statistics
void display_statistics(float readings[], int count) {
    float average = calculate_average_temperature(readings, count);
    printf("Total Readings: %d\n", count);
    printf("Average Temperature: %.2f °C\n", average);
}

// Main function to execute the temperature monitoring
int main() {
    srand(time(NULL)); // Seed for random number generation
    float temperature_readings[MAX_READINGS];
    int readings_count = 0;

    // Simulating temperature readings
    while (readings_count < MAX_READINGS) {
        float current_reading = generate_random_temperature(-10.0, 50.0);
        temperature_readings[readings_count] = current_reading;

        printf("New Temperature Reading: %.2f °C\n", current_reading);

        readings_count++;
        if (readings_count % 10 == 0) { // Log every 10 readings
            log_temperature_readings(temperature_readings, readings_count);
            display_statistics(temperature_readings, readings_count);
        }
        
        // Simulating a delay for new readings (1 second)
        sleep(1);
    }

    // Final logging
    log_temperature_readings(temperature_readings, readings_count);
    display_statistics(temperature_readings, readings_count);

    return 0;
}