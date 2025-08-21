//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MAX_TEMP_SAMPLES 100

struct temp_sample {
    time_t timestamp;
    double temperature;
};

void add_temp_sample(struct temp_sample *samples, int *sample_count, double temperature) {
    if (*sample_count >= MAX_TEMP_SAMPLES) {
        printf("Temperature sample buffer is full.\n");
        return;
    }

    samples[*sample_count].timestamp = time(NULL);
    samples[*sample_count].temperature = temperature;
    (*sample_count)++;
}

void print_temp_samples(struct temp_sample *samples, int sample_count) {
    printf("Temperature samples:\n");
    for (int i = 0; i < sample_count; i++) {
        printf("%s: %.2f\n", ctime(&samples[i].timestamp), samples[i].temperature);
    }
}

int main() {
    struct temp_sample temp_samples[MAX_TEMP_SAMPLES];
    int temp_sample_count = 0;
    double current_temperature = 25.0;

    while (1) {
        // Simulate temperature changes
        current_temperature += (rand() % 10 - 5) / 100.0;
        add_temp_sample(temp_samples, &temp_sample_count, current_temperature);

        // Print temperature samples every minute
        if (temp_sample_count >= 10) {
            print_temp_samples(temp_samples, temp_sample_count);
            temp_sample_count = 0;
        }

        sleep(60); // Sleep for 1 minute
    }

    return 0;
}