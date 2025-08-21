//Falcon-180B DATASET v1.0 Category: CPU usage monitor ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <sys/time.h>
#include <sys/resource.h>
#include <unistd.h>

#define TOTAL_PROCESSORS 8
#define INTERVAL_SEC 5

void print_cpu_usage(double *prev_cpu_usage, double *curr_cpu_usage) {
    int i;
    double total_cpu_usage = 0.0;

    for (i = 0; i < TOTAL_PROCESSORS; ++i) {
        total_cpu_usage += (curr_cpu_usage[i] - prev_cpu_usage[i]) * 100.0;
    }

    printf("CPU Usage: %.2f%%\n", total_cpu_usage / TOTAL_PROCESSORS);
}

int main(int argc, char *argv[]) {
    struct rusage prev_rusage, curr_rusage;
    double prev_cpu_usage[TOTAL_PROCESSORS], curr_cpu_usage[TOTAL_PROCESSORS];
    int i;

    if (getrusage(RUSAGE_SELF, &prev_rusage)!= 0) {
        perror("getrusage");
        exit(1);
    }

    for (i = 0; i < TOTAL_PROCESSORS; ++i) {
        prev_cpu_usage[i] = (double)prev_rusage.ru_utime.tv_sec +
            (double)prev_rusage.ru_utime.tv_usec / 1000000.0;
    }

    while (1) {
        if (getrusage(RUSAGE_SELF, &curr_rusage)!= 0) {
            perror("getrusage");
            exit(1);
        }

        for (i = 0; i < TOTAL_PROCESSORS; ++i) {
            curr_cpu_usage[i] = (double)curr_rusage.ru_utime.tv_sec +
                (double)curr_rusage.ru_utime.tv_usec / 1000000.0;
        }

        print_cpu_usage(prev_cpu_usage, curr_cpu_usage);

        usleep(INTERVAL_SEC * 1000000);

        memcpy(prev_cpu_usage, curr_cpu_usage, sizeof(prev_cpu_usage));
    }

    return 0;
}