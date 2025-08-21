//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MAX_TEMP_SAMPLES 100
#define SAMPLE_INTERVAL_SEC 1

struct temp_sample {
    time_t timestamp;
    double temperature;
};

int main() {
    FILE *fp;
    struct temp_sample temp_samples[MAX_TEMP_SAMPLES];
    int num_samples = 0;
    double avg_temp = 0;
    double min_temp = 1e100;
    double max_temp = -1e100;
    double temp;
    time_t start_time, end_time;

    fp = fopen("temp_log.txt", "w");
    if (fp == NULL) {
        printf("Error: Failed to open temp_log.txt\n");
        exit(1);
    }

    time(&start_time);
    while (1) {
        time(&end_time);
        if (difftime(end_time, start_time) >= SAMPLE_INTERVAL_SEC) {
            temp = rand() % 100; // simulate random temperature
            fprintf(fp, "%ld %lf\n", end_time, temp);
            fflush(fp);

            if (num_samples >= MAX_TEMP_SAMPLES) {
                num_samples = 0;
            }
            temp_samples[num_samples].timestamp = end_time;
            temp_samples[num_samples].temperature = temp;
            num_samples++;

            start_time = end_time;
        }
        usleep(100000); // sleep for 100ms
    }

    fclose(fp);

    printf("Temperature log saved to temp_log.txt\n");
    return 0;
}