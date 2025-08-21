//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_TEMP_SAMPLES 100
#define MIN_TEMP_THRESHOLD 40
#define MAX_TEMP_THRESHOLD 60

struct temp_sample {
    time_t timestamp;
    float temp;
};

int main() {
    struct temp_sample temp_samples[MAX_TEMP_SAMPLES];
    int num_samples = 0;
    float avg_temp = 0.0;
    float min_temp = MAX_TEMP_THRESHOLD;
    float max_temp = MIN_TEMP_THRESHOLD;

    srand(time(NULL));

    while (num_samples < MAX_TEMP_SAMPLES) {
        struct temp_sample sample;
        sample.timestamp = time(NULL);
        sample.temp = rand() % 100 + 1.0;

        if (sample.temp < MIN_TEMP_THRESHOLD || sample.temp > MAX_TEMP_THRESHOLD) {
            continue;
        }

        temp_samples[num_samples++] = sample;

        if (sample.temp < min_temp) {
            min_temp = sample.temp;
        }

        if (sample.temp > max_temp) {
            max_temp = sample.temp;
        }
    }

    printf("Temperature Monitor\n");
    printf("--------------------\n");
    printf("Number of samples: %d\n", num_samples);
    printf("Minimum temperature: %.2f\n", min_temp);
    printf("Maximum temperature: %.2f\n", max_temp);
    printf("Average temperature: %.2f\n", avg_temp);

    return 0;
}