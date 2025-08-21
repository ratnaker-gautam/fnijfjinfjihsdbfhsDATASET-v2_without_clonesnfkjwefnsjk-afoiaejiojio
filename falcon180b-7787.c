//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MAX_TEMP_SAMPLES 1000
#define TEMP_SAMPLE_INTERVAL 1 // in seconds

int main(void) {
    double temp_samples[MAX_TEMP_SAMPLES];
    int temp_sample_count = 0;
    double current_temp = 0;
    double min_temp = 1000;
    double max_temp = -1000;
    double avg_temp = 0;
    double temp_delta = 0;
    time_t start_time = time(NULL);

    printf("Starting temperature monitor...\n");

    while (1) {
        if (temp_sample_count >= MAX_TEMP_SAMPLES) {
            break;
        }

        current_temp = rand() % 100; // simulate temperature reading

        temp_samples[temp_sample_count] = current_temp;
        temp_sample_count++;

        if (temp_sample_count == 1) {
            min_temp = max_temp = current_temp;
        } else {
            if (current_temp < min_temp) {
                min_temp = current_temp;
            }

            if (current_temp > max_temp) {
                max_temp = current_temp;
            }
        }

        avg_temp = 0;

        for (int i = 0; i < temp_sample_count; i++) {
            avg_temp += temp_samples[i];
        }

        avg_temp /= temp_sample_count;

        temp_delta = abs(current_temp - avg_temp);

        printf("Current temperature: %.2f°C\n", current_temp);
        printf("Average temperature: %.2f°C\n", avg_temp);
        printf("Minimum temperature: %.2f°C\n", min_temp);
        printf("Maximum temperature: %.2f°C\n", max_temp);
        printf("Temperature delta: %.2f°C\n", temp_delta);

        fflush(stdout);

        sleep(TEMP_SAMPLE_INTERVAL);
    }

    printf("Temperature monitor stopped.\n");

    return 0;
}