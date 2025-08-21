//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>

#define MAX_TEMP_SAMPLES 1000
#define SAMPLE_RATE 10

struct TempSample {
    time_t timestamp;
    double temperature;
};

void init() {
    srand(time(NULL));
}

double generateRandomTemp() {
    return rand() % 100 + 10;
}

int main() {
    init();

    struct TempSample tempSamples[MAX_TEMP_SAMPLES];
    int numSamples = 0;

    while (numSamples < MAX_TEMP_SAMPLES) {
        double temp = generateRandomTemp();
        struct TempSample sample = {time(NULL), temp};
        tempSamples[numSamples++] = sample;

        printf("%.2f\n", temp);
        fflush(stdout);
        usleep(SAMPLE_RATE * 1000000);
    }

    double avgTemp = 0;
    int numSamplesInLastMinute = 0;

    for (int i = numSamples - 1; i >= 0; i--) {
        struct TempSample sample = tempSamples[i];
        double temp = sample.temperature;

        if (difftime(time(NULL), sample.timestamp) < 60) {
            avgTemp += temp;
            numSamplesInLastMinute++;
        }
    }

    avgTemp /= numSamplesInLastMinute;

    printf("Average temperature in the last minute: %.2f\n", avgTemp);

    return 0;
}