//GPT-4o-mini DATASET v1.0 Category: Temperature monitor ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

#define MAX_READINGS 100
#define MIN_TEMP -50
#define MAX_TEMP 120
#define INTERVAL 5 // seconds

typedef struct {
    time_t timestamp;
    float temperature;
} TemperatureReading;

void log_temperature(TemperatureReading readings[], int count) {
    FILE *file = fopen("temperature_log.txt", "a");
    if (file == NULL) {
        perror("Could not open log file");
        return;
    }

    for (int i = 0; i < count; i++) {
        fprintf(file, "Time: %s | Temperature: %.2f °C\n", 
                ctime(&readings[i].timestamp), readings[i].temperature);
    }

    fclose(file);
}

float read_temperature() {
    // Simulate reading from a temperature sensor
    return MIN_TEMP + (rand() % (MAX_TEMP - MIN_TEMP + 1)) + ((float)(rand() % 100) / 100);
}

void display_temperature(TemperatureReading *reading) {
    printf("Time: %s | Temperature: %.2f °C\n", 
           ctime(&reading->timestamp), reading->temperature);
}

int main() {
    srand(time(NULL)); // Seed for random temperature generation
    TemperatureReading readings[MAX_READINGS];
    int count = 0;

    printf("Starting temperature monitor...\n");

    while (count < MAX_READINGS) {
        time(&readings[count].timestamp);
        readings[count].temperature = read_temperature();
        display_temperature(&readings[count]);
        
        count++;

        // Log readings to file every 10 readings
        if (count % 10 == 0) {
            log_temperature(readings + (count - 10), 10);
        }

        sleep(INTERVAL);
    }

    // Log any remaining readings
    if (count % 10 != 0) {
        log_temperature(readings + (count - count % 10), count % 10);
    }

    printf("Temperature monitoring finished. Logs are available in temperature_log.txt\n");
    return 0;
}