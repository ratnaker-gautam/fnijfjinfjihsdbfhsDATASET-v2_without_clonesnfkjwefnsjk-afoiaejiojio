//Falcon-180B DATASET v1.0 Category: System boot optimizer ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define MAX_PROCESSES 100
#define MAX_PROCESS_NAME_LENGTH 50

typedef struct process_t {
    char name[MAX_PROCESS_NAME_LENGTH];
    int priority;
    int burst_time;
    int waiting_time;
    int turnaround_time;
} Process;

void init_processes(Process* processes) {
    int i;
    for (i = 0; i < MAX_PROCESSES; i++) {
        processes[i].priority = 0;
        processes[i].burst_time = 0;
        processes[i].waiting_time = 0;
        processes[i].turnaround_time = 0;
    }
}

int compare_processes(const void* a, const void* b) {
    const Process* process_a = (const Process*)a;
    const Process* process_b = (const Process*)b;

    if (process_a->priority > process_b->priority) {
        return 1;
    } else if (process_a->priority < process_b->priority) {
        return -1;
    } else {
        return 0;
    }
}

void schedule_processes(Process* processes, int num_processes) {
    qsort(processes, num_processes, sizeof(Process), compare_processes);

    int i;
    for (i = 0; i < num_processes; i++) {
        printf("Process %s executed with priority %d\n", processes[i].name, processes[i].priority);
    }
}

int main() {
    Process processes[MAX_PROCESSES];
    init_processes(processes);

    int num_processes = 0;
    while (num_processes < MAX_PROCESSES) {
        printf("Enter process name (max %d characters): ", MAX_PROCESS_NAME_LENGTH - 1);
        scanf("%s", processes[num_processes].name);

        printf("Enter process priority (0-99): ");
        scanf("%d", &processes[num_processes].priority);

        printf("Enter process burst time (in milliseconds): ");
        scanf("%d", &processes[num_processes].burst_time);

        num_processes++;
    }

    schedule_processes(processes, num_processes);

    return 0;
}