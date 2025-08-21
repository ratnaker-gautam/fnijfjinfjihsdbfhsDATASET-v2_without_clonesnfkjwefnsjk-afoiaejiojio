//GPT-4o-mini DATASET v1.0 Category: Temperature monitor ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

#define MAX_READINGS 100 // Maximum number of temperature readings
#define WARNING_THRESHOLD 30 // Temperature threshold for alert
#define LOG_FILE "temperature_log.txt"

// Function prototypes
void log_temperature(float temperature);
void send_alert(float temperature);
void display_readings(float readings[], int count);
float get_random_temperature(float min, float max);

int main() {
    float temperature_readings[MAX_READINGS];
    int readings_count = 0;

    // Seed the random number generator
    srand(time(NULL));

    printf("Temperature Monitor Program\n");
    printf("============================\n");

    while (readings_count < MAX_READINGS) {
        // Simulate reading temperature from a sensor
        float current_temperature = get_random_temperature(15.0, 40.0);
        temperature_readings[readings_count] = current_temperature;
        
        // Log the temperature
        log_temperature(current_temperature);

        // Check for temperature alerts
        if (current_temperature > WARNING_THRESHOLD) {
            send_alert(current_temperature);
        }

        readings_count++;
        sleep(1); // Simulate time delay of one second for readings
    }

    // Display the recorded readings
    display_readings(temperature_readings, readings_count);
    
    return 0;
}

// Function to log temperature readings to a file
void log_temperature(float temperature) {
    FILE *file = fopen(LOG_FILE, "a");
    if (file == NULL) {
        perror("Unable to open log file");
        return;
    }

    time_t now;
    time(&now);
    fprintf(file, "Time: %sTemperature: %.2f°C\n", ctime(&now), temperature);
    fclose(file);
}

// Function to send an alert if temperature exceeds threshold
void send_alert(float temperature) {
    printf("ALERT! High temperature detected: %.2f°C\n", temperature);
}

// Function to display the recorded temperature readings
void display_readings(float readings[], int count) {
    printf("\nRecorded Temperature Readings:\n");
    printf("==============================\n");

    for (int i = 0; i < count; i++) {
        printf("Reading %d: %.2f°C\n", i + 1, readings[i]);
    }
}

// Function to generate a random temperature between min and max
float get_random_temperature(float min, float max) {
    return min + (float)rand() / ((float)RAND_MAX / (max - min));
}