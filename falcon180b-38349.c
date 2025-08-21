//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <math.h>
#include <limits.h>

#define MAX_TEMPERATURE_SAMPLES 100
#define MIN_TEMPERATURE -273.15
#define MAX_TEMPERATURE 1000.0

typedef struct {
    double temperature;
    time_t timestamp;
} TemperatureSample;

TemperatureSample temperatureSamples[MAX_TEMPERATURE_SAMPLES];
int temperatureSampleIndex = 0;

double calculateAverageTemperature(int startIndex, int endIndex) {
    double sum = 0.0;
    int count = 0;

    for (int i = startIndex; i <= endIndex; i++) {
        if (temperatureSamples[i].temperature >= MIN_TEMPERATURE && temperatureSamples[i].temperature <= MAX_TEMPERATURE) {
            sum += temperatureSamples[i].temperature;
            count++;
        }
    }

    return sum / count;
}

void addTemperatureSample(double temperature) {
    if (temperatureSampleIndex >= MAX_TEMPERATURE_SAMPLES) {
        temperatureSampleIndex = 0;
    }

    temperatureSamples[temperatureSampleIndex].temperature = temperature;
    temperatureSamples[temperatureSampleIndex].timestamp = time(NULL);

    temperatureSampleIndex++;
}

void printTemperatureSamples() {
    for (int i = 0; i < temperatureSampleIndex; i++) {
        printf("%.2f | %s\n", temperatureSamples[i].temperature, ctime(&temperatureSamples[i].timestamp));
    }
}

int main() {
    srand(time(NULL));

    for (int i = 0; i < 10; i++) {
        double temperature = rand() % 1000 / 100.0;
        addTemperatureSample(temperature);
    }

    printf("Temperature samples:\n");
    printTemperatureSamples();

    double averageTemperature = calculateAverageTemperature(0, temperatureSampleIndex - 1);
    printf("\nAverage temperature: %.2f\n", averageTemperature);

    return 0;
}