//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MAX_TEMP_SAMPLES 100

typedef struct {
    int temp;
    time_t timestamp;
} TempSample;

int main() {
    TempSample tempSamples[MAX_TEMP_SAMPLES];
    int numSamples = 0;
    double avgTemp = 0.0;
    double maxTemp = -1000.0;
    double minTemp = 1000.0;

    srand(time(NULL));

    while (numSamples < MAX_TEMP_SAMPLES) {
        int temp = rand() % 100;
        time_t timestamp = time(NULL);

        if (numSamples == 0) {
            avgTemp = temp;
            maxTemp = temp;
            minTemp = temp;
        } else {
            avgTemp = ((avgTemp * numSamples) + temp) / (numSamples + 1);
            if (temp > maxTemp) {
                maxTemp = temp;
            }
            if (temp < minTemp) {
                minTemp = temp;
            }
        }

        tempSamples[numSamples].temp = temp;
        tempSamples[numSamples].timestamp = timestamp;
        numSamples++;
    }

    printf("Temperature samples collected:\n");
    printf("-----------------------------\n");
    printf("  Sample # | Temperature (C) | Timestamp\n");
    printf("-----------------------------\n");

    for (int i = 0; i < numSamples; i++) {
        struct tm *t = localtime(&tempSamples[i].timestamp);
        printf("%4d | %4d | %s\n", i + 1, tempSamples[i].temp, asctime(t));
    }

    printf("\nAverage temperature: %.1f C\n", avgTemp);
    printf("Maximum temperature: %.1f C\n", maxTemp);
    printf("Minimum temperature: %.1f C\n", minTemp);

    return 0;
}