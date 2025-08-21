//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_TEMP_SAMPLES 100
#define SAMPLE_RATE 1000 // in milliseconds

typedef struct {
    double temp;
    time_t timestamp;
} TemperatureSample;

int main() {
    int num_samples = 0;
    TemperatureSample samples[MAX_TEMP_SAMPLES];
    int sample_index = 0;
    double avg_temp = 0.0;
    double min_temp = 1000.0;
    double max_temp = -1000.0;

    srand(time(NULL)); // seed the random number generator with current time

    // initialize the first sample with a random temperature
    samples[0].temp = rand() % 100;
    samples[0].timestamp = time(NULL);

    while (num_samples < MAX_TEMP_SAMPLES) {
        sample_index = (sample_index + 1) % MAX_TEMP_SAMPLES;
        samples[sample_index].temp = rand() % 100;
        samples[sample_index].timestamp = time(NULL);

        // update the average temperature
        avg_temp += samples[sample_index].temp;

        // update the minimum and maximum temperatures
        if (samples[sample_index].temp < min_temp) {
            min_temp = samples[sample_index].temp;
        }
        if (samples[sample_index].temp > max_temp) {
            max_temp = samples[sample_index].temp;
        }

        num_samples++;
    }

    // print the results
    printf("Average Temperature: %.2f\n", avg_temp / num_samples);
    printf("Minimum Temperature: %.2f\n", min_temp);
    printf("Maximum Temperature: %.2f\n", max_temp);

    return 0;
}