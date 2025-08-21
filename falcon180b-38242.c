//Falcon-180B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define MAX_PROCESSES 10
#define MAX_PROCESS_NAME_LENGTH 10

struct process {
    int id;
    char name[MAX_PROCESS_NAME_LENGTH];
    int burst_time;
    int waiting_time;
    int turnaround_time;
};

void init_processes(struct process *processes) {
    int i;
    for (i = 0; i < MAX_PROCESSES; i++) {
        processes[i].id = i + 1;
        processes[i].name[0] = '\0';
        processes[i].burst_time = rand() % 100 + 1;
        processes[i].waiting_time = 0;
        processes[i].turnaround_time = 0;
    }
}

void print_processes(struct process *processes) {
    int i;
    for (i = 0; i < MAX_PROCESSES; i++) {
        printf("Process %d: %s (Burst time: %d)\n", processes[i].id, processes[i].name, processes[i].burst_time);
    }
}

int compare_processes(const void *a, const void *b) {
    struct process *p1 = (struct process *) a;
    struct process *p2 = (struct process *) b;
    return p1->burst_time - p2->burst_time;
}

void execute_process(struct process *processes, int current_time) {
    int i, j;
    for (i = 0; i < MAX_PROCESSES; i++) {
        if (processes[i].burst_time > current_time) {
            processes[i].burst_time -= current_time;
            break;
        }
    }
    for (j = 0; j < MAX_PROCESSES; j++) {
        if (j!= i && processes[j].burst_time <= current_time && processes[j].waiting_time > 0) {
            processes[j].waiting_time--;
        }
    }
}

int main() {
    struct process processes[MAX_PROCESSES];
    init_processes(processes);
    printf("Initial processes:\n");
    print_processes(processes);

    qsort(processes, MAX_PROCESSES, sizeof(struct process), compare_processes);
    printf("\nProcesses sorted by burst time:\n");
    print_processes(processes);

    int current_time = 0;
    while (current_time < 100) {
        execute_process(processes, current_time);
        current_time++;
        printf("\nCurrent time: %d\n", current_time);
        printf("Processes:\n");
        print_processes(processes);
    }

    return 0;
}