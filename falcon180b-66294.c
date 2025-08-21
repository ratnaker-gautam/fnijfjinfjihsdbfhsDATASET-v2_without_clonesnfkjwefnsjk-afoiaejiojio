//Falcon-180B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PROCESSES 100
#define MAX_PROCESS_NAME_LENGTH 20
#define MAX_PROCESS_PRIORITY 10

struct Process {
    char name[MAX_PROCESS_NAME_LENGTH];
    int priority;
    int burst_time;
    int waiting_time;
    int turnaround_time;
};

void initialize_processes(struct Process* processes) {
    for (int i = 0; i < MAX_PROCESSES; i++) {
        processes[i].priority = rand() % MAX_PROCESS_PRIORITY;
        processes[i].burst_time = rand() % 100;
        processes[i].waiting_time = 0;
        processes[i].turnaround_time = 0;
    }
}

int compare_processes(const void* a, const void* b) {
    struct Process* process_a = (struct Process*)a;
    struct Process* process_b = (struct Process*)b;
    return process_a->priority - process_b->priority;
}

void print_processes(struct Process* processes) {
    for (int i = 0; i < MAX_PROCESSES; i++) {
        printf("%s (%d)\n", processes[i].name, processes[i].priority);
    }
}

void execute_process(struct Process* process) {
    printf("Executing process %s with priority %d\n", process->name, process->priority);
    fflush(stdout);
    usleep(process->burst_time * 1000);
}

void run_cpu_scheduling_algorithm(struct Process* processes, int algorithm) {
    printf("Running CPU scheduling algorithm %d\n", algorithm);
    switch(algorithm) {
        case 1: // Round Robin
            printf("Round Robin\n");
            for (int i = 0; i < MAX_PROCESSES; i++) {
                execute_process(processes + i);
            }
            break;
        case 2: // Shortest Job First
            printf("Shortest Job First\n");
            qsort(processes, MAX_PROCESSES, sizeof(struct Process), compare_processes);
            for (int i = 0; i < MAX_PROCESSES; i++) {
                execute_process(processes + i);
            }
            break;
        case 3: // Priority Scheduling
            printf("Priority Scheduling\n");
            for (int i = 0; i < MAX_PROCESSES; i++) {
                execute_process(processes + i);
            }
            break;
        default:
            printf("Invalid algorithm\n");
            break;
    }
}

int main() {
    srand(time(NULL));
    struct Process processes[MAX_PROCESSES];
    initialize_processes(processes);
    print_processes(processes);
    run_cpu_scheduling_algorithm(processes, 1);
    return 0;
}