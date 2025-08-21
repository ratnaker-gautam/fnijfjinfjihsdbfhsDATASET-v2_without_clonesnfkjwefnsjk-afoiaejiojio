//Falcon-180B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <limits.h>

#define MAX_PROCESSES 100
#define MAX_PROCESS_NAME 20
#define MAX_BURST_TIME 100

struct process {
    int id;
    char name[MAX_PROCESS_NAME];
    int burst_time;
    int waiting_time;
    int turnaround_time;
};

void init_processes(struct process* processes, int num_processes) {
    for (int i = 0; i < num_processes; i++) {
        processes[i].id = i + 1;
        sprintf(processes[i].name, "Process %d", i + 1);
        processes[i].burst_time = rand() % MAX_BURST_TIME + 1;
    }
}

int compare_burst_time(const void* a, const void* b) {
    const struct process* p1 = a;
    const struct process* p2 = b;
    return (p1->burst_time - p2->burst_time);
}

void print_processes(struct process* processes, int num_processes) {
    for (int i = 0; i < num_processes; i++) {
        printf("%-10d %-20s %-10d\n", processes[i].id, processes[i].name, processes[i].burst_time);
    }
}

int main() {
    srand(time(NULL));

    int num_processes = rand() % MAX_PROCESSES + 1;
    struct process processes[MAX_PROCESSES];
    init_processes(processes, num_processes);

    qsort(processes, num_processes, sizeof(struct process), compare_burst_time);

    print_processes(processes, num_processes);

    return 0;
}