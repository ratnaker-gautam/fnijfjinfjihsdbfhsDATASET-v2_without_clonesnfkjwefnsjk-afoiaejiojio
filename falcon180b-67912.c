//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MAX_TEMP_SAMPLES 1000

struct temp_sample {
    time_t timestamp;
    double temperature;
};

int main() {
    struct temp_sample temp_samples[MAX_TEMP_SAMPLES];
    int num_samples = 0;
    double avg_temp = 0;
    double min_temp = 1000;
    double max_temp = -1000;
    time_t start_time = time(NULL);

    printf("Starting temperature monitor...\n");

    while (num_samples < MAX_TEMP_SAMPLES) {
        if (difftime(time(NULL), start_time) >= 60) {
            break;
        }

        double temp = rand() % 100;
        temp_samples[num_samples].timestamp = time(NULL);
        temp_samples[num_samples].temperature = temp;
        num_samples++;

        avg_temp += temp;

        if (temp < min_temp) {
            min_temp = temp;
        }

        if (temp > max_temp) {
            max_temp = temp;
        }
    }

    printf("Temperature monitoring complete.\n");

    printf("Average temperature: %.2f\n", avg_temp / num_samples);
    printf("Minimum temperature: %.2f\n", min_temp);
    printf("Maximum temperature: %.2f\n", max_temp);

    return 0;
}