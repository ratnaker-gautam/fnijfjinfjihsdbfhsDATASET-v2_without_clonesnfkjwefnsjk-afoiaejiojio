//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MAX_TEMP_SAMPLES 100
#define TEMP_SAMPLE_INTERVAL 1 // in seconds
#define MIN_TEMP -273.15 // in Celsius
#define MAX_TEMP 1000 // in Celsius

typedef struct {
    double temp;
    time_t timestamp;
} TempSample;

int main() {
    TempSample tempSamples[MAX_TEMP_SAMPLES];
    int numTempSamples = 0;
    double avgTemp = 0.0;
    int i;

    // Initialize random seed
    srand(time(NULL));

    // Loop until user presses Ctrl+C
    while(1) {
        // Generate a random temperature between MIN_TEMP and MAX_TEMP
        double temp = MIN_TEMP + (MAX_TEMP - MIN_TEMP) * rand() / RAND_MAX;

        // Add the temperature sample to the array
        if (numTempSamples < MAX_TEMP_SAMPLES) {
            tempSamples[numTempSamples].temp = temp;
            tempSamples[numTempSamples].timestamp = time(NULL);
            numTempSamples++;
        } else {
            printf("Temperature buffer full.\n");
        }

        // Calculate the average temperature over the last 10 seconds
        double sumTemp = 0.0;
        int numTempSamplesInInterval = 0;
        for (i = 0; i < numTempSamples; i++) {
            if (difftime(tempSamples[i].timestamp, time(NULL)) <= TEMP_SAMPLE_INTERVAL) {
                sumTemp += tempSamples[i].temp;
                numTempSamplesInInterval++;
            } else {
                break;
            }
        }
        avgTemp = sumTemp / numTempSamplesInInterval;

        // Print the current temperature and average temperature over the last 10 seconds
        printf("Current temperature: %.2f°C\n", temp);
        printf("Average temperature over the last 10 seconds: %.2f°C\n", avgTemp);

        // Wait for TEMP_SAMPLE_INTERVAL seconds before taking another temperature sample
        sleep(TEMP_SAMPLE_INTERVAL);
    }

    return 0;
}