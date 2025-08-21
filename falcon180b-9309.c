//Falcon-180B DATASET v1.0 Category: CPU usage monitor ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <sys/time.h>
#include <sys/resource.h>
#include <string.h>

#define MAX_PROCESSES 1000

struct process {
    pid_t pid;
    char name[64];
    int cpu_usage;
};

int get_cpu_usage(pid_t pid, int *cpu_percent) {
    struct rusage usage;
    if (getrusage(RUSAGE_SELF, &usage)) {
        printf("Error getting CPU usage for process %d\n", pid);
        return -1;
    }

    *cpu_percent = (int) (100.0 * (double) usage.ru_utime.tv_sec + (double) usage.ru_utime.tv_usec / 1000000.0);
    return 0;
}

int compare_processes(const void *a, const void *b) {
    struct process *p1 = (struct process *) a;
    struct process *p2 = (struct process *) b;

    if (p1->cpu_usage > p2->cpu_usage) {
        return -1;
    } else if (p1->cpu_usage < p2->cpu_usage) {
        return 1;
    } else {
        return 0;
    }
}

int main() {
    int num_processes = 0;
    struct process processes[MAX_PROCESSES];

    FILE *fp;
    char line[1024];
    fp = fopen("/proc/stat", "r");
    if (fp == NULL) {
        printf("Error opening /proc/stat\n");
        exit(1);
    }

    while (fgets(line, sizeof(line), fp)!= NULL) {
        sscanf(line, "cpu %d %d %d %d", &processes[num_processes].cpu_usage, NULL, NULL, NULL);
        num_processes++;
    }

    fclose(fp);

    printf("PID\tName\tCPU Usage\n");

    for (int i = 0; i < num_processes; i++) {
        sprintf(processes[i].name, "Process %d", i);
    }

    qsort(processes, num_processes, sizeof(struct process), compare_processes);

    for (int i = 0; i < num_processes; i++) {
        int pid = i;
        int cpu_percent;
        get_cpu_usage(pid, &cpu_percent);

        printf("%d\t%s\t%d%%\n", pid, processes[i].name, cpu_percent);
    }

    return 0;
}