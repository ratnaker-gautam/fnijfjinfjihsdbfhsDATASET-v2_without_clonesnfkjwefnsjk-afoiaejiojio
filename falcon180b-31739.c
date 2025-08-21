//Falcon-180B DATASET v1.0 Category: System boot optimizer ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PROCESSES 100
#define MAX_PROCESS_NAME_LEN 100

typedef struct process {
    char name[MAX_PROCESS_NAME_LEN];
    int priority;
    int burst_time;
    int waiting_time;
    int turnaround_time;
} Process;

void init_processes(Process *processes) {
    int i;

    for (i = 0; i < MAX_PROCESSES; i++) {
        processes[i].name[0] = '\0';
        processes[i].priority = 0;
        processes[i].burst_time = 0;
        processes[i].waiting_time = 0;
        processes[i].turnaround_time = 0;
    }
}

int compare_processes(const void *a, const void *b) {
    const Process *process_a = (const Process *)a;
    const Process *process_b = (const Process *)b;

    if (process_a->priority > process_b->priority) {
        return 1;
    } else if (process_a->priority < process_b->priority) {
        return -1;
    } else {
        return 0;
    }
}

void print_processes(Process *processes) {
    int i;

    for (i = 0; i < MAX_PROCESSES; i++) {
        if (processes[i].name[0]!= '\0') {
            printf("%s\tPriority: %d\tBurst Time: %d\tWaiting Time: %d\tTurnaround Time: %d\n",
                   processes[i].name, processes[i].priority, processes[i].burst_time,
                   processes[i].waiting_time, processes[i].turnaround_time);
        }
    }
}

int main() {
    int num_processes;
    Process processes[MAX_PROCESSES];

    init_processes(processes);

    printf("Enter the number of processes: ");
    scanf("%d", &num_processes);

    printf("Enter the process name, priority, and burst time:\n");

    for (int i = 0; i < num_processes; i++) {
        scanf("%s %d %d", processes[i].name, &processes[i].priority, &processes[i].burst_time);
    }

    qsort(processes, num_processes, sizeof(Process), compare_processes);

    printf("Processes sorted by priority:\n");
    print_processes(processes);

    return 0;
}