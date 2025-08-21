//Falcon-180B DATASET v1.0 Category: RAM usage monitor ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/time.h>
#include <sys/resource.h>

#define MAX_PROCESSES 100

typedef struct {
    pid_t pid;
    char name[16];
    int ram_usage;
} Process;

void update_process_ram_usage(Process *process) {
    struct rusage usage;
    if (getrusage(RUSAGE_SELF, &usage) == -1) {
        perror("getrusage");
        exit(EXIT_FAILURE);
    }
    process->ram_usage = usage.ru_maxrss * getpagesize();
}

void print_process_info(Process *process) {
    printf("PID: %d\tName: %s\tRAM usage: %d KB\n", process->pid, process->name, process->ram_usage / 1024);
}

int compare_processes_by_ram_usage(const void *a, const void *b) {
    const Process *process_a = (const Process *)a;
    const Process *process_b = (const Process *)b;
    return process_b->ram_usage - process_a->ram_usage;
}

int main() {
    int num_processes = 0;
    Process processes[MAX_PROCESSES];

    printf("RAM usage monitor\n");
    printf("=================\n");

    while (1) {
        printf("\n");
        for (int i = 0; i < num_processes; i++) {
            update_process_ram_usage(&processes[i]);
            print_process_info(&processes[i]);
        }

        qsort(processes, num_processes, sizeof(Process), compare_processes_by_ram_usage);

        printf("\nTop 10 processes by RAM usage:\n");
        for (int i = 0; i < 10 && i < num_processes; i++) {
            print_process_info(&processes[i]);
        }

        sleep(5);
    }

    return 0;
}