//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_SAMPLES 100
#define SAMPLE_RATE 1000

typedef struct {
    int temperature;
    int timestamp;
} TemperatureSample;

int main() {
    int i;
    TemperatureSample samples[MAX_SAMPLES];
    double average = 0;
    int max_temperature = 0;
    int min_temperature = 0;
    int max_index = 0;
    int min_index = 0;

    for (i = 0; i < MAX_SAMPLES; i++) {
        samples[i].temperature = rand() % 100;
        samples[i].timestamp = i * SAMPLE_RATE;
    }

    printf("Temperature Monitor Example\n");
    printf("---------------------------------\n");
    printf("Sample\tTemperature\tTimestamp\n");

    for (i = 0; i < MAX_SAMPLES; i++) {
        printf("%d\t\t%d\t\t%d\n", i + 1, samples[i].temperature, samples[i].timestamp);
        if (samples[i].temperature > max_temperature) {
            max_temperature = samples[i].temperature;
            max_index = i;
        }
        if (samples[i].temperature < min_temperature) {
            min_temperature = samples[i].temperature;
            min_index = i;
        }
    }

    average = (double) sum_array(samples, MAX_SAMPLES) / MAX_SAMPLES;

    printf("\n");
    printf("Average Temperature: %d\n", (int) average);
    printf("Maximum Temperature: %d at sample %d\n", max_temperature, max_index + 1);
    printf("Minimum Temperature: %d at sample %d\n", min_temperature, min_index + 1);

    return 0;
}

int sum_array(TemperatureSample arr[], int n) {
    int sum = 0;
    int i;

    for (i = 0; i < n; i++) {
        sum += arr[i].temperature;
    }

    return sum;
}