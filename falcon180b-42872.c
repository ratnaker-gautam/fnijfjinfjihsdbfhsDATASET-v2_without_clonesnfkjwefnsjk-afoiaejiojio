//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MAX_TEMP_SAMPLES 100
#define SAMPLE_INTERVAL 1 // in seconds

struct temp_sample {
    time_t timestamp;
    double temperature;
};

int main() {
    int i, num_samples = 0;
    double avg_temp = 0.0;
    struct temp_sample temp_samples[MAX_TEMP_SAMPLES];
    time_t current_time;

    srand(time(NULL)); // seed the random number generator

    while (1) {
        current_time = time(NULL);

        // generate a random temperature between 0 and 100 degrees Celsius
        double temp = rand() % 101;

        // add the temperature sample to the array
        temp_samples[num_samples].timestamp = current_time;
        temp_samples[num_samples].temperature = temp;
        num_samples++;

        // calculate the average temperature of the last 10 samples
        if (num_samples > 10) {
            avg_temp = 0.0;
            for (i = num_samples - 10; i < num_samples; i++) {
                avg_temp += temp_samples[i].temperature;
            }
            avg_temp /= 10;
            printf("Current temperature: %.2f degrees Celsius\n", avg_temp);
        }

        // remove the oldest sample if the array is full
        if (num_samples == MAX_TEMP_SAMPLES) {
            temp_samples[0].timestamp = 0;
            temp_samples[0].temperature = 0;
            num_samples--;
        }

        // wait for the next sample interval
        usleep(SAMPLE_INTERVAL * 1000000);
    }

    return 0;
}