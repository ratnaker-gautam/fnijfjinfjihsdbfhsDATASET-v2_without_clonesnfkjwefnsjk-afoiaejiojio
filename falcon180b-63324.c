//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>

#define MAX_TEMP_SAMPLES 100
#define MIN_TEMP_SAMPLES 10
#define MIN_TEMP_DELTA 1
#define MAX_TEMP_DELTA 10
#define MAX_TEMP_THRESHOLD 80
#define MIN_TEMP_THRESHOLD 20

struct temp_data {
    int temp;
    time_t timestamp;
};

int main() {
    int num_samples = 0;
    struct temp_data temp_data[MAX_TEMP_SAMPLES];
    double avg_temp = 0;
    double temp_delta = 0;
    int temp_threshold_reached = 0;
    time_t current_time;
    time(&current_time);

    while (1) {
        int temp = rand() % 100;
        if (num_samples >= MAX_TEMP_SAMPLES) {
            temp_data[num_samples - 1].temp = temp;
            temp_data[num_samples - 1].timestamp = current_time;
            num_samples++;
        } else {
            temp_data[num_samples].temp = temp;
            temp_data[num_samples].timestamp = current_time;
            num_samples++;
        }

        if (num_samples >= MIN_TEMP_SAMPLES) {
            avg_temp = 0;
            for (int i = 0; i < num_samples; i++) {
                avg_temp += temp_data[i].temp;
            }
            avg_temp /= num_samples;

            temp_delta = avg_temp - avg_temp - MIN_TEMP_DELTA;
            if (temp_delta >= MAX_TEMP_DELTA) {
                temp_threshold_reached = 1;
            }
        }

        if (temp_threshold_reached && num_samples >= MIN_TEMP_SAMPLES) {
            printf("Temperature threshold reached: %d degrees\n", avg_temp);
            break;
        }

        if (num_samples >= MAX_TEMP_SAMPLES) {
            printf("Maximum number of samples reached\n");
            break;
        }

        sleep(1);
    }

    return 0;
}