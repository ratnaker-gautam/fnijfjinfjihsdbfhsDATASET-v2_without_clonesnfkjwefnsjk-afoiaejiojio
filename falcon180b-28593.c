//Falcon-180B DATASET v1.0 Category: CPU usage monitor ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <sys/resource.h>
#include <sys/time.h>
#include <unistd.h>

#define PROCESS_COUNT 10
#define SLEEP_TIME 5

void print_cpu_usage(int cpu_percentage) {
    printf("CPU usage: %d%%\n", cpu_percentage);
}

int main() {
    int process_count = PROCESS_COUNT;
    int sleep_time = SLEEP_TIME;
    int i;

    struct rusage usage;

    // Get initial CPU usage
    getrusage(RUSAGE_SELF, &usage);
    int initial_cpu_percentage = (int) (100 * (double) usage.ru_utime.tv_sec + (double) usage.ru_utime.tv_usec / 1000000);

    printf("Starting %d processes...\n", process_count);

    // Fork processes
    for (i = 0; i < process_count; i++) {
        if (fork() == 0) {
            while (1) {
                sleep(sleep_time);
            }
        }
    }

    // Wait for processes to finish
    for (i = 0; i < process_count; i++) {
        wait(NULL);
    }

    // Get final CPU usage
    getrusage(RUSAGE_SELF, &usage);
    int final_cpu_percentage = (int) (100 * (double) usage.ru_utime.tv_sec + (double) usage.ru_utime.tv_usec / 1000000);

    int cpu_percentage_diff = final_cpu_percentage - initial_cpu_percentage;

    printf("CPU usage increased by %d%%\n", cpu_percentage_diff);

    return 0;
}