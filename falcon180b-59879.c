//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define MAX_TEMP_SAMPLES 100
#define TEMP_SAMPLE_INTERVAL 5
#define TEMP_THRESHOLD 35

int main() {
    FILE *temp_file;
    char temp_filename[30];
    int temp_count = 0;
    int temp_sample_interval_count = 0;
    double temp_samples[MAX_TEMP_SAMPLES];
    double current_temp;
    time_t start_time;
    time_t end_time;
    double elapsed_time;
    double temp_diff;
    double temp_rate;
    int temp_threshold_exceeded = 0;

    temp_file = fopen("temp.txt", "r");
    if (temp_file == NULL) {
        printf("Error: temp.txt not found.\n");
        return 1;
    }

    srand(time(NULL));
    start_time = time(NULL);

    while (temp_count < MAX_TEMP_SAMPLES) {
        current_temp = rand() % 50 + 20;
        fprintf(temp_file, "%.2f\n", current_temp);
        temp_samples[temp_count] = current_temp;
        temp_count++;
        temp_sample_interval_count++;
        if (temp_sample_interval_count == TEMP_SAMPLE_INTERVAL) {
            temp_sample_interval_count = 0;
            fclose(temp_file);
            temp_file = fopen("temp.txt", "r");
            if (temp_file == NULL) {
                printf("Error: temp.txt not found.\n");
                return 1;
            }
        }
        usleep(1000000 / 50);
    }

    end_time = time(NULL);
    elapsed_time = difftime(end_time, start_time);

    for (int i = 0; i < MAX_TEMP_SAMPLES; i++) {
        temp_diff = temp_samples[i+1] - temp_samples[i];
        temp_rate = temp_diff / TEMP_SAMPLE_INTERVAL;
        if (temp_rate >= TEMP_THRESHOLD) {
            temp_threshold_exceeded = 1;
            printf("Temperature threshold exceeded at %.2f degrees Celsius.\n", temp_samples[i]);
        }
    }

    if (temp_threshold_exceeded == 0) {
        printf("No temperature threshold exceeded.\n");
    }

    fclose(temp_file);
    return 0;
}