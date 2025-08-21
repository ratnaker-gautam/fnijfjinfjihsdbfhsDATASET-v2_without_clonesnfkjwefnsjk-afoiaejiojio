//GEMINI-pro DATASET v1.0 Category: Temperature monitor ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>
#include <unistd.h>

#define SAMPLES_PER_SECOND 100
#define SAMPLES_PER_MINUTE (SAMPLES_PER_SECOND * 60)
#define SAMPLES_PER_HOUR (SAMPLES_PER_MINUTE * 60)
#define SAMPLES_PER_DAY (SAMPLES_PER_HOUR * 24)

typedef struct {
    float temperature;
    time_t timestamp;
} TemperatureSample;

int main() {
    // Create an array to store the temperature samples
    TemperatureSample samples[SAMPLES_PER_DAY];

    // Initialize the temperature samples
    for (int i = 0; i < SAMPLES_PER_DAY; i++) {
        samples[i].temperature = 20.0 + (rand() % 10) / 10.0;
        samples[i].timestamp = time(NULL) + i * (60 / SAMPLES_PER_SECOND);
    }

    // Print the temperature samples
    printf("Temperature Samples:\n");
    for (int i = 0; i < SAMPLES_PER_DAY; i++) {
        printf("%d: %.2fC\n", samples[i].timestamp, samples[i].temperature);
    }

    // Calculate the average temperature
    float average_temperature = 0.0;
    for (int i = 0; i < SAMPLES_PER_DAY; i++) {
        average_temperature += samples[i].temperature;
    }
    average_temperature /= SAMPLES_PER_DAY;

    // Print the average temperature
    printf("Average Temperature: %.2fC\n", average_temperature);

    // Calculate the maximum temperature
    float maximum_temperature = 0.0;
    for (int i = 0; i < SAMPLES_PER_DAY; i++) {
        if (samples[i].temperature > maximum_temperature) {
            maximum_temperature = samples[i].temperature;
        }
    }

    // Print the maximum temperature
    printf("Maximum Temperature: %.2fC\n", maximum_temperature);

    // Calculate the minimum temperature
    float minimum_temperature = 0.0;
    for (int i = 0; i < SAMPLES_PER_DAY; i++) {
        if (samples[i].temperature < minimum_temperature) {
            minimum_temperature = samples[i].temperature;
        }
    }

    // Print the minimum temperature
    printf("Minimum Temperature: %.2fC\n", minimum_temperature);

    return 0;
}