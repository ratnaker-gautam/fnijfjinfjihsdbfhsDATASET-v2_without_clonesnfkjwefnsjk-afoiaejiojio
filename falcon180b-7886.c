//Falcon-180B DATASET v1.0 Category: CPU usage monitor ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <sys/time.h>
#include <sys/resource.h>

#define TOTAL_CPU_CORES 4
#define SLEEP_SECONDS 1
#define CPU_USAGE_THRESHOLD 50

int main() {
    int i;
    struct rusage usage;
    double total_cpu_usage = 0.0;
    double threshold_reached = 0;

    for (i = 0; i < TOTAL_CPU_CORES; i++) {
        getrusage(RUSAGE_SELF, &usage);
        total_cpu_usage += ((double)usage.ru_utime.tv_sec +
                             (double)usage.ru_utime.tv_usec / 1000000.0) /
                            (double)SLEEP_SECONDS;
    }

    printf("Initial CPU Usage: %.2f%%\n", total_cpu_usage * 100.0);

    while (1) {
        sleep(SLEEP_SECONDS);

        for (i = 0; i < TOTAL_CPU_CORES; i++) {
            getrusage(RUSAGE_SELF, &usage);
            total_cpu_usage += ((double)usage.ru_utime.tv_sec +
                                 (double)usage.ru_utime.tv_usec / 1000000.0) /
                                (double)SLEEP_SECONDS;
        }

        if (total_cpu_usage >= CPU_USAGE_THRESHOLD) {
            threshold_reached = 1;
        } else {
            threshold_reached = 0;
        }

        printf("Current CPU Usage: %.2f%%\n", total_cpu_usage * 100.0);

        if (threshold_reached) {
            printf("CPU usage has exceeded the threshold of %d%%\n",
                   CPU_USAGE_THRESHOLD);
            exit(0);
        }
    }

    return 0;
}