//Falcon-180B DATASET v1.0 Category: CPU usage monitor ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <sys/time.h>
#include <unistd.h>

#define NUM_SAMPLES 10
#define SAMPLE_INTERVAL 1 // in seconds

double get_cpu_usage() {
    FILE *file = fopen("/proc/stat", "r");
    if (file == NULL) {
        perror("Error opening /proc/stat");
        exit(1);
    }

    int total_ticks[2], idle_ticks[2];
    if (fscanf(file, "cpu %*d %*d %*d %*d %d %*d %*d %*d %d", &total_ticks[0], &total_ticks[1])!= 2) {
        fprintf(stderr, "Error reading /proc/stat\n");
        exit(1);
    }

    fclose(file);

    usleep(SAMPLE_INTERVAL * 1000000); // wait for SAMPLE_INTERVAL seconds

    file = fopen("/proc/stat", "r");
    if (file == NULL) {
        perror("Error opening /proc/stat");
        exit(1);
    }

    if (fscanf(file, "cpu %*d %*d %*d %*d %d %*d %*d %*d %d", &idle_ticks[0], &idle_ticks[1])!= 2) {
        fprintf(stderr, "Error reading /proc/stat\n");
        exit(1);
    }

    fclose(file);

    double total_ticks_double[2] = {(double)total_ticks[0], (double)total_ticks[1]};
    double idle_ticks_double[2] = {(double)idle_ticks[0], (double)idle_ticks[1]};
    double delta_ticks[2];

    for (int i = 0; i < 2; i++) {
        delta_ticks[i] = idle_ticks_double[i] - total_ticks_double[i];
    }

    double cpu_usage = 100.0 - (delta_ticks[0] + delta_ticks[1]) / (double)SAMPLE_INTERVAL;

    return cpu_usage;
}

int main() {
    double cpu_usage;
    int i;

    for (i = 0; i < NUM_SAMPLES; i++) {
        cpu_usage = get_cpu_usage();
        printf("CPU usage: %.2f%%\n", cpu_usage);
        usleep(SAMPLE_INTERVAL * 1000000); // wait for SAMPLE_INTERVAL seconds
    }

    return 0;
}