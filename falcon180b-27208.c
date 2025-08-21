//Falcon-180B DATASET v1.0 Category: CPU usage monitor ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <sys/time.h>
#include <sys/resource.h>

#define INTERVAL 3 // in seconds

void print_cpu_usage(double cpu_percent) {
    printf("CPU Usage: %.2f%%\n", cpu_percent);
}

int main() {
    struct rusage usage;
    int file;
    double cpu_percent;
    int interval_ms = INTERVAL * 1000;

    if ((file = open("/proc/self/stat", O_RDONLY)) == -1) {
        printf("Error opening /proc/self/stat\n");
        exit(1);
    }

    if (read(file, &usage, sizeof(struct rusage))!= sizeof(struct rusage)) {
        printf("Error reading /proc/self/stat\n");
        exit(1);
    }

    close(file);

    while (1) {
        sleep(interval_ms);

        if ((file = open("/proc/self/stat", O_RDONLY)) == -1) {
            printf("Error opening /proc/self/stat\n");
            exit(1);
        }

        if (read(file, &usage, sizeof(struct rusage))!= sizeof(struct rusage)) {
            printf("Error reading /proc/self/stat\n");
            exit(1);
        }

        cpu_percent = (double)usage.ru_utime.tv_sec + (double)usage.ru_utime.tv_usec / 1000000;
        cpu_percent /= (double)interval_ms / 1000;
        cpu_percent *= 100;

        print_cpu_usage(cpu_percent);

        close(file);
    }

    return 0;
}