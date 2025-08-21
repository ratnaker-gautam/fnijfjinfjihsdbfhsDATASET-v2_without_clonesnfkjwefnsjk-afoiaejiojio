//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>

#define MAX_TEMP_SAMPLES 1000
#define TEMP_SAMPLE_INTERVAL_MS 1000

typedef struct {
    float temp;
    time_t timestamp;
} TempSample;

int main() {
    int i;
    float avgTemp = 0.0;
    float maxTemp = -1000.0;
    float minTemp = 1000.0;
    TempSample tempSamples[MAX_TEMP_SAMPLES];

    srand(time(NULL));

    for (i = 0; i < MAX_TEMP_SAMPLES; i++) {
        tempSamples[i].temp = rand() % 100;
        tempSamples[i].timestamp = time(NULL);
    }

    printf("Initial temperature samples:\n");
    for (i = 0; i < MAX_TEMP_SAMPLES; i++) {
        printf("%d: %.2f (%.2f)\n", i+1, tempSamples[i].temp, tempSamples[i].temp / 100.0);
    }

    while (1) {
        sleep(TEMP_SAMPLE_INTERVAL_MS);

        float newTemp = rand() % 100;
        time_t newTimestamp = time(NULL);

        if (i >= MAX_TEMP_SAMPLES) {
            i = 0;
        }

        tempSamples[i].temp = newTemp;
        tempSamples[i].timestamp = newTimestamp;

        printf("New temperature sample: %.2f (%.2f)\n", newTemp, newTemp / 100.0);

        avgTemp = 0.0;
        maxTemp = -1000.0;
        minTemp = 1000.0;

        for (int j = 0; j < MAX_TEMP_SAMPLES; j++) {
            avgTemp += tempSamples[j].temp;

            if (tempSamples[j].temp > maxTemp) {
                maxTemp = tempSamples[j].temp;
            }

            if (tempSamples[j].temp < minTemp) {
                minTemp = tempSamples[j].temp;
            }
        }

        avgTemp /= MAX_TEMP_SAMPLES;

        printf("Average temperature: %.2f\n", avgTemp);
        printf("Maximum temperature: %.2f\n", maxTemp);
        printf("Minimum temperature: %.2f\n", minTemp);

        i++;
    }

    return 0;
}