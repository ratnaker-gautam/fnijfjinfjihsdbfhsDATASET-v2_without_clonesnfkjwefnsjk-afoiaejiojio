//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define TRUE 1
#define FALSE 0

#define MAX_TEMPERATURE_SAMPLES 100
#define TEMPERATURE_SAMPLE_INTERVAL 10 // seconds

typedef struct {
    time_t timestamp;
    double temperature;
} TemperatureSample;

TemperatureSample temperatureSamples[MAX_TEMPERATURE_SAMPLES];
int currentTemperatureSampleIndex = 0;

double getCurrentTemperature() {
    double temperature = rand() % 100; // simulate random temperature readings
    return temperature;
}

void addTemperatureSample() {
    time_t currentTime = time(NULL);
    temperatureSamples[currentTemperatureSampleIndex].timestamp = currentTime;
    temperatureSamples[currentTemperatureSampleIndex].temperature = getCurrentTemperature();

    if (currentTemperatureSampleIndex == MAX_TEMPERATURE_SAMPLES - 1) {
        currentTemperatureSampleIndex = 0;
    } else {
        currentTemperatureSampleIndex++;
    }
}

void printTemperatureSamples() {
    int i;
    for (i = 0; i < MAX_TEMPERATURE_SAMPLES; i++) {
        printf("%d: %.2f\n", temperatureSamples[i].timestamp, temperatureSamples[i].temperature);
    }
}

int main() {
    srand(time(NULL));

    while (TRUE) {
        addTemperatureSample();
        sleep(TEMPERATURE_SAMPLE_INTERVAL);
    }

    return 0;
}