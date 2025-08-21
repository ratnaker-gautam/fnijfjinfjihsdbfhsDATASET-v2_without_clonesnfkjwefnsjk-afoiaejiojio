//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_TEMP_SAMPLES 100

struct temp_sample {
    time_t timestamp;
    double temperature;
};

void record_temp(struct temp_sample *samples, int *sample_count, double temp) {
    time_t now = time(NULL);
    struct tm *tm_now = localtime(&now);
    char timestamp_str[32];
    strftime(timestamp_str, sizeof(timestamp_str), "%Y-%m-%d %H:%M:%S", tm_now);
    printf("Recording temperature at %s: %.2f\n", timestamp_str, temp);

    if (*sample_count >= MAX_TEMP_SAMPLES) {
        printf("Maximum sample count reached. Discarding new sample.\n");
        return;
    }

    samples[*sample_count].timestamp = now;
    samples[*sample_count].temperature = temp;
    (*sample_count)++;
}

void print_temp_stats(struct temp_sample *samples, int sample_count) {
    double min_temp = samples[0].temperature;
    double max_temp = samples[0].temperature;
    double avg_temp = 0.0;

    for (int i = 0; i < sample_count; i++) {
        if (samples[i].temperature < min_temp) {
            min_temp = samples[i].temperature;
        }
        if (samples[i].temperature > max_temp) {
            max_temp = samples[i].temperature;
        }
        avg_temp += samples[i].temperature;
    }

    avg_temp /= sample_count;

    printf("Minimum temperature: %.2f\n", min_temp);
    printf("Maximum temperature: %.2f\n", max_temp);
    printf("Average temperature: %.2f\n", avg_temp);
}

int main() {
    struct temp_sample samples[MAX_TEMP_SAMPLES];
    int sample_count = 0;

    srand(time(NULL));

    for (int i = 0; i < MAX_TEMP_SAMPLES; i++) {
        double temp = rand() % 41 + 20; // Generate random temperature between 20 and 60 degrees Celsius
        record_temp(samples, &sample_count, temp);
        sleep(60); // Wait one minute between samples
    }

    print_temp_stats(samples, sample_count);

    return 0;
}