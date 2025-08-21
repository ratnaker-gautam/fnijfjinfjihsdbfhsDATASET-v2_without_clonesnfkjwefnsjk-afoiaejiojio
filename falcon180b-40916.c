//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define TRUE 1
#define FALSE 0
#define MAX_TEMP_SAMPLES 10
#define MAX_TEMP_RANGE 100
#define MIN_TEMP_RANGE 0

typedef struct {
    double temp;
    time_t timestamp;
} TempSample;

TempSample tempSamples[MAX_TEMP_SAMPLES];
int tempSampleIndex = 0;
double maxTemp = MIN_TEMP_RANGE;
double minTemp = MAX_TEMP_RANGE;
double avgTemp = 0;
double currTemp = 0;
double tempRange = 0;

void addTempSample(double temp) {
    if (tempSampleIndex >= MAX_TEMP_SAMPLES) {
        tempSampleIndex = 0;
    }
    tempSamples[tempSampleIndex].temp = temp;
    tempSamples[tempSampleIndex].timestamp = time(NULL);
    tempSampleIndex++;
}

void printTempSamples() {
    for (int i = 0; i < MAX_TEMP_SAMPLES; i++) {
        printf("%.2f - %ld\n", tempSamples[i].temp, tempSamples[i].timestamp);
    }
}

void calculateTempStats() {
    maxTemp = MIN_TEMP_RANGE;
    minTemp = MAX_TEMP_RANGE;
    avgTemp = 0;
    currTemp = 0;
    tempRange = 0;

    for (int i = 0; i < MAX_TEMP_SAMPLES; i++) {
        currTemp += tempSamples[i].temp;
        if (tempSamples[i].temp > maxTemp) {
            maxTemp = tempSamples[i].temp;
        }
        if (tempSamples[i].temp < minTemp) {
            minTemp = tempSamples[i].temp;
        }
    }

    avgTemp = currTemp / MAX_TEMP_SAMPLES;
    tempRange = maxTemp - minTemp;
}

int main() {
    srand(time(NULL));

    for (int i = 0; i < 100; i++) {
        double temp = rand() % MAX_TEMP_RANGE + MIN_TEMP_RANGE;
        addTempSample(temp);
        usleep(100000);
    }

    printTempSamples();
    calculateTempStats();

    printf("Max Temp: %.2f\n", maxTemp);
    printf("Min Temp: %.2f\n", minTemp);
    printf("Avg Temp: %.2f\n", avgTemp);
    printf("Temp Range: %.2f\n", tempRange);

    return 0;
}