//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_TEMP_SAMPLES 100

typedef struct {
    double temp;
    time_t timestamp;
} TempSample;

TempSample tempSamples[MAX_TEMP_SAMPLES];

int numTempSamples = 0;

double getAverageTemp() {
    double sum = 0;
    int count = 0;

    for (int i = 0; i < numTempSamples; i++) {
        sum += tempSamples[i].temp;
        count++;
    }

    return sum / count;
}

void addTempSample(double temp) {
    if (numTempSamples >= MAX_TEMP_SAMPLES) {
        printf("Error: Temperature sample buffer is full.\n");
        return;
    }

    tempSamples[numTempSamples].temp = temp;
    tempSamples[numTempSamples].timestamp = time(NULL);
    numTempSamples++;
}

void printTempHistory() {
    printf("Temperature History:\n");

    for (int i = 0; i < numTempSamples; i++) {
        printf("%s - %.2f C\n", ctime(&tempSamples[i].timestamp), tempSamples[i].temp);
    }
}

int main() {
    double currentTemp = 0;

    while (1) {
        currentTemp = getAverageTemp();

        printf("Current temperature: %.2f C\n", currentTemp);

        if (currentTemp > 30) {
            printf("Warning: Temperature is too high!\n");
        } else if (currentTemp < 20) {
            printf("Warning: Temperature is too low!\n");
        }

        sleep(10);
    }

    return 0;
}