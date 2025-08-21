//Falcon-180B DATASET v1.0 Category: CPU usage monitor ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/time.h>
#include <sys/resource.h>
#include <math.h>

#define MAX_SAMPLES 100
#define SAMPLE_INTERVAL 1 // seconds

struct sample {
    double cpu_usage;
    time_t timestamp;
};

void get_cpu_usage(double *cpu_percent) {
    struct rusage usage;
    getrusage(RUSAGE_SELF, &usage);
    *cpu_percent = (double)usage.ru_utime.tv_sec + (double)usage.ru_utime.tv_usec / 1000000;
}

int main() {
    struct sample samples[MAX_SAMPLES];
    int sample_count = 0;
    double prev_cpu_usage = 0;

    for (;;) {
        struct timeval tv;
        gettimeofday(&tv, NULL);
        time_t now = tv.tv_sec;

        if (sample_count == MAX_SAMPLES) {
            sample_count = 0;
        }

        double cpu_usage;
        get_cpu_usage(&cpu_usage);

        if (sample_count > 0) {
            double delta_cpu_usage = cpu_usage - prev_cpu_usage;
            double delta_time = difftime(now, samples[sample_count - 1].timestamp);

            if (delta_time > SAMPLE_INTERVAL) {
                samples[sample_count].cpu_usage = delta_cpu_usage / delta_time;
                samples[sample_count].timestamp = now;
                sample_count++;
            }
        } else {
            samples[sample_count].cpu_usage = cpu_usage;
            samples[sample_count].timestamp = now;
            sample_count++;
        }

        prev_cpu_usage = cpu_usage;

        sleep(SAMPLE_INTERVAL);
    }

    return 0;
}