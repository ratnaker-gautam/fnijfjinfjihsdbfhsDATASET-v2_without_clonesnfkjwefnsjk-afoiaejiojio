//Falcon-180B DATASET v1.0 Category: CPU usage monitor ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <sys/time.h>
#include <sys/resource.h>
#include <unistd.h>
#include <string.h>

#define NUM_SAMPLES 10

struct sample {
    float cpu_usage;
    time_t timestamp;
};

void get_cpu_usage(float *cpu_usage) {
    struct rusage usage;
    if (getrusage(RUSAGE_SELF, &usage) == -1) {
        perror("getrusage");
        exit(EXIT_FAILURE);
    }
    *cpu_usage = (float)usage.ru_utime.tv_sec + (float)usage.ru_utime.tv_usec / 1000000.0;
}

int main() {
    struct sample samples[NUM_SAMPLES];
    float current_cpu_usage, total_cpu_usage = 0.0;
    time_t start_time, end_time, current_time;

    if (gettimeofday(&start_time, NULL) == -1) {
        perror("gettimeofday");
        exit(EXIT_FAILURE);
    }

    for (int i = 0; i < NUM_SAMPLES; i++) {
        if (gettimeofday(&current_time, NULL) == -1) {
            perror("gettimeofday");
            exit(EXIT_FAILURE);
        }

        get_cpu_usage(&current_cpu_usage);
        samples[i].cpu_usage = current_cpu_usage;
        samples[i].timestamp = current_time;

        total_cpu_usage += current_cpu_usage;
    }

    printf("CPU Usage Report\n");
    printf("-----------------\n");

    printf("Total CPU usage: %.2f%%\n", total_cpu_usage * 100.0);

    for (int i = 0; i < NUM_SAMPLES; i++) {
        struct tm *tm;
        tm = localtime(&samples[i].timestamp);
        char timestamp_str[80];
        strftime(timestamp_str, 80, "%Y-%m-%d %H:%M:%S", tm);

        printf("Sample %d (%s): %.2f%%\n", i+1, timestamp_str, samples[i].cpu_usage * 100.0);
    }

    return 0;
}