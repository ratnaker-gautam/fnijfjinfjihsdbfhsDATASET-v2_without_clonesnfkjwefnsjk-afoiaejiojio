//GPT-4o-mini DATASET v1.0 Category: Temperature monitor ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

#define MAX_READINGS 100
#define THRESHOLD_UPPER 75.0
#define THRESHOLD_LOWER 32.0
#define SLEEP_DURATION 2 // Sleep duration in seconds

typedef struct {
    time_t timestamp;
    float temperature;
} TemperatureReading;

void logReading(TemperatureReading readings[], int count) {
    FILE *file = fopen("temperature_log.txt", "a");
    if (file != NULL) {
        fprintf(file, "Timestamp\tTemperature\n");
        for (int i = 0; i < count; i++) {
            fprintf(file, "%ld\t%.2f\n", readings[i].timestamp, readings[i].temperature);
        }
        fclose(file);
    } else {
        perror("Error opening log file");
    }
}

float generateTemperature() {
    // Simulating temperature readings between 30 and 80 degrees Fahrenheit
    return (float)(rand() % 51 + 30);
}

void checkTemperature(float temperature) {
    if (temperature > THRESHOLD_UPPER) {
        printf("Warning: High temperature detected! %.2f°F\n", temperature);
    } else if (temperature < THRESHOLD_LOWER) {
        printf("Warning: Low temperature detected! %.2f°F\n", temperature);
    } else {
        printf("Temperature is normal: %.2f°F\n", temperature);
    }
}

void displayReadings(TemperatureReading readings[], int count) {
    printf("\nTemperature Readings:\n");
    printf("Timestamp\tTemperature\n");
    for (int i = 0; i < count; i++) {
        printf("%ld\t%.2f\n", readings[i].timestamp, readings[i].temperature);
    }
}

int main() {
    srand(time(NULL));

    TemperatureReading readings[MAX_READINGS];
    int count = 0;

    while (count < MAX_READINGS) {
        float currentTemperature = generateTemperature();
        time_t currentTime = time(NULL);

        readings[count].timestamp = currentTime;
        readings[count].temperature = currentTemperature;
        count++;

        checkTemperature(currentTemperature);
        sleep(SLEEP_DURATION);
    }

    logReading(readings, count);
    displayReadings(readings, count);

    return 0;
}