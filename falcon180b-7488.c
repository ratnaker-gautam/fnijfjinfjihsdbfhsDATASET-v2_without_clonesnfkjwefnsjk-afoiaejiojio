//Falcon-180B DATASET v1.0 Category: CPU usage monitor ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <sys/resource.h>
#include <unistd.h>

#define MAX_PROCESSES 1024

typedef struct {
    int pid;
    int cpu_usage;
} process_t;

void get_cpu_usage(int pid, float *cpu_percent) {
    struct rusage usage;
    if (getrusage(RUSAGE_SELF, &usage) == -1) {
        perror("getrusage");
        exit(1);
    }

    *cpu_percent = (float)usage.ru_utime.tv_sec + (float)usage.ru_utime.tv_usec / 1000000;
}

int main() {
    int num_processes = 0;
    process_t processes[MAX_PROCESSES];

    FILE *fp;
    char line[1024];
    fp = fopen("/proc/stat", "r");
    if (fp == NULL) {
        perror("/proc/stat");
        exit(1);
    }

    while (fgets(line, sizeof(line), fp)!= NULL) {
        if (sscanf(line, "cpu %d %*s", &num_processes) == 1) {
            break;
        }
    }

    fclose(fp);

    if (num_processes > MAX_PROCESSES) {
        printf("Error: Maximum number of processes (%d) exceeded.\n", MAX_PROCESSES);
        exit(1);
    }

    for (int i = 0; i < num_processes; i++) {
        processes[i].pid = i;
    }

    while (1) {
        sleep(1);

        for (int i = 0; i < num_processes; i++) {
            float cpu_percent;
            get_cpu_usage(processes[i].pid, &cpu_percent);

            printf("PID %d CPU usage: %.2f%%\n", processes[i].pid, cpu_percent);
        }
    }

    return 0;
}