//GPT-4o-mini DATASET v1.0 Category: Temperature monitor ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_READINGS 100
#define TEMP_LOW_THRESHOLD 15.0
#define TEMP_HIGH_THRESHOLD 25.0
#define FILE_NAME "temperature_log.txt"

// Function to simulate reading from a temperature sensor
float read_temperature() {
    // Simulate some temperature values between 10 to 35 degrees Celsius
    return (float)(rand() % 251) / 10.0 + 10.0;
}

// Function to log temperature readings to a file
void log_temperature(float temp) {
    FILE *file = fopen(FILE_NAME, "a");
    if (file == NULL) {
        perror("Unable to open log file");
        exit(EXIT_FAILURE);
    }

    time_t now;
    time(&now);
    fprintf(file, "Temperature: %.2f°C, Timestamp: %s", temp, ctime(&now));
    fclose(file);
}

// Function to check temperature and print alerts
void check_temperature(float temp) {
    if (temp < TEMP_LOW_THRESHOLD) {
        printf("Alert: Temperature is too low! (%.2f°C)\n", temp);
    } else if (temp > TEMP_HIGH_THRESHOLD) {
        printf("Alert: Temperature is too high! (%.2f°C)\n", temp);
    } else {
        printf("Temperature is normal (%.2f°C)\n", temp);
    }
}

// Main function for the temperature monitoring program
int main() {
    srand(time(NULL)); // Seed the random number generator

    float temperature_readings[MAX_READINGS];
    int readings_count = 0;

    printf("Temperature Monitoring System\n");
    printf("---------------------------------\n");

    while (readings_count < MAX_READINGS) {
        float current_temp = read_temperature();
        temperature_readings[readings_count] = current_temp;

        // Log the temperature
        log_temperature(current_temp);
        
        // Check the temperature and print any alerts
        check_temperature(current_temp);
        
        readings_count++;

        // Simulate a delay for each reading
        sleep(1);
    }

    printf("\nMonitoring session completed. Total readings: %d\n", readings_count);
    printf("Log file '%s' created/updated.\n", FILE_NAME);

    return 0;
}