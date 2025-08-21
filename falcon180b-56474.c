//Falcon-180B DATASET v1.0 Category: CPU usage monitor ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <sys/time.h>
#include <sys/resource.h>
#include <unistd.h>

#define BUF_SIZE 1024

struct rusage usage;

void get_cpu_usage(double *cpu_percent) {
    struct timeval tv;
    gettimeofday(&tv, NULL);
    if (getrusage(RUSAGE_SELF, &usage) == -1) {
        perror("getrusage");
        exit(1);
    }

    *cpu_percent = (double) usage.ru_utime.tv_sec + (double) usage.ru_utime.tv_usec / 1000000.0;
    *cpu_percent /= tv.tv_sec + tv.tv_usec / 1000000.0;
}

int main() {
    FILE *file;
    char buf[BUF_SIZE];
    double cpu_percent;

    file = fopen("/proc/cpuinfo", "r");
    if (file == NULL) {
        perror("fopen");
        exit(1);
    }

    while (fgets(buf, BUF_SIZE, file)!= NULL) {
        if (strstr(buf, "model name")!= NULL) {
            printf("CPU model: %s\n", strtok(buf, ": "));
        } else if (strstr(buf, "cpu MHz")!= NULL) {
            printf("CPU frequency: %s MHz\n", strtok(buf, ": "));
        }
    }

    fclose(file);

    while (1) {
        get_cpu_usage(&cpu_percent);
        printf("CPU usage: %.2f%%\n", cpu_percent);
        sleep(1);
    }

    return 0;
}