//Falcon-180B DATASET v1.0 Category: CPU usage monitor ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <sys/time.h>
#include <sys/resource.h>
#include <unistd.h>

#define MAX_PROCESSES 100

typedef struct {
    int pid;
    double cpu_usage;
} Process;

void get_cpu_usage(int pid, double *cpu_usage) {
    struct rusage usage;
    if (getrusage(RUSAGE_SELF, &usage) == -1) {
        perror("getrusage");
        exit(1);
    }
    *cpu_usage = (double)usage.ru_utime.tv_sec + (double)usage.ru_utime.tv_usec / 1000000;
}

void print_processes(Process *processes, int num_processes) {
    printf("PID\tCPU Usage\n");
    for (int i = 0; i < num_processes; i++) {
        printf("%d\t%.2f\n", processes[i].pid, processes[i].cpu_usage);
    }
}

int main() {
    Process processes[MAX_PROCESSES];
    int num_processes = 0;

    while (1) {
        sleep(1);

        int max_processes = getdtablesize();
        for (int i = 0; i < max_processes; i++) {
            if (processes[i].pid == 0) {
                processes[i].pid = fork();
                if (processes[i].pid == 0) {
                    exit(0);
                } else if (processes[i].pid < 0) {
                    perror("fork");
                    exit(1);
                }
            }
        }

        for (int i = 0; i < num_processes; i++) {
            get_cpu_usage(processes[i].pid, &processes[i].cpu_usage);
        }

        print_processes(processes, num_processes);
    }

    return 0;
}