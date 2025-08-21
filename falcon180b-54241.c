//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_TEMP_SAMPLES 1000

int main() {
    int num_temp_samples = 0;
    float temp_samples[MAX_TEMP_SAMPLES];
    float avg_temp = 0;
    float max_temp = -1000;
    float min_temp = 1000;
    float current_temp = 0;
    int i = 0;
    int j = 0;
    time_t start_time;
    time_t end_time;
    double elapsed_time;

    srand(time(NULL));
    start_time = time(NULL);

    while (num_temp_samples < MAX_TEMP_SAMPLES) {
        current_temp = rand() % 1000;
        temp_samples[num_temp_samples] = current_temp;
        num_temp_samples++;
        if (num_temp_samples == MAX_TEMP_SAMPLES) {
            break;
        }
    }

    end_time = time(NULL);
    elapsed_time = difftime(end_time, start_time);

    avg_temp = (float) (elapsed_time / (float) MAX_TEMP_SAMPLES);

    for (i = 0; i < num_temp_samples; i++) {
        if (temp_samples[i] > max_temp) {
            max_temp = temp_samples[i];
        }
        if (temp_samples[i] < min_temp) {
            min_temp = temp_samples[i];
        }
    }

    printf("Average temperature: %.2f\n", avg_temp);
    printf("Maximum temperature: %.2f\n", max_temp);
    printf("Minimum temperature: %.2f\n", min_temp);

    return 0;
}