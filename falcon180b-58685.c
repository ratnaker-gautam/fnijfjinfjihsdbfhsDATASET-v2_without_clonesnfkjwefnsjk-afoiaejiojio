//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define TRUE 1
#define FALSE 0
#define MAX_TEMP_SAMPLES 100

typedef struct {
    int temp;
    int timestamp;
} TempSample;

void addTempSample(TempSample* samples, int index, int temp, int timestamp) {
    if (index >= MAX_TEMP_SAMPLES) {
        printf("Error: Temp sample buffer is full.\n");
        return;
    }

    samples[index].temp = temp;
    samples[index].timestamp = timestamp;
}

void printTempSamples(TempSample* samples, int numSamples) {
    printf("Temperature samples:\n");
    for (int i = 0; i < numSamples; i++) {
        printf("Sample %d: %.2f C at %d\n", i + 1, (samples[i].temp - 32) * (5.0 / 9.0), samples[i].timestamp);
    }
}

int main() {
    TempSample tempSamples[MAX_TEMP_SAMPLES];
    int numSamples = 0;

    while (TRUE) {
        int temp = rand() % 100;
        int timestamp = time(NULL);

        addTempSample(tempSamples, numSamples, temp, timestamp);
        numSamples++;

        if (numSamples == MAX_TEMP_SAMPLES) {
            printTempSamples(tempSamples, MAX_TEMP_SAMPLES);
            numSamples = 0;
        }
    }

    return 0;
}