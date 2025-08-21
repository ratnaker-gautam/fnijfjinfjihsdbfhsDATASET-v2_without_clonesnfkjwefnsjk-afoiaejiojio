//Falcon-180B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PROCESSES 10
#define MAX_PROCESS_NAME_LENGTH 20
#define MAX_PRIORITY 10
#define MAX_WAIT_TIME 100

typedef struct {
    char name[MAX_PROCESS_NAME_LENGTH];
    int priority;
    int burst_time;
    int waiting_time;
    int turnaround_time;
    int start_time;
    int end_time;
    int cpu_time;
} Process;

void init_processes(Process *processes) {
    for (int i = 0; i < MAX_PROCESSES; i++) {
        sprintf(processes[i].name, "Process %d", i + 1);
        processes[i].priority = rand() % MAX_PRIORITY;
        processes[i].burst_time = rand() % 100;
        processes[i].waiting_time = 0;
        processes[i].turnaround_time = 0;
        processes[i].start_time = 0;
        processes[i].end_time = 0;
        processes[i].cpu_time = 0;
    }
}

void print_processes(Process *processes) {
    for (int i = 0; i < MAX_PROCESSES; i++) {
        printf("%-20s %-10d %-10d %-10d %-10d %-10d %-10d\n",
               processes[i].name, processes[i].priority,
               processes[i].burst_time, processes[i].waiting_time,
               processes[i].turnaround_time, processes[i].start_time,
               processes[i].end_time);
    }
}

void execute_processes(Process *processes, int quantum) {
    int current_time = 0;
    int completed_processes = 0;
    int current_process = 0;

    while (completed_processes < MAX_PROCESSES) {
        if (processes[current_process].start_time == 0 &&
            processes[current_process].burst_time > 0) {
            processes[current_process].start_time = current_time;
        }

        if (processes[current_process].start_time > 0 &&
            processes[current_process].burst_time > 0) {
            if (current_time - processes[current_process].start_time >=
                    processes[current_process].burst_time) {
                processes[current_process].burst_time = 0;
            } else {
                processes[current_process].burst_time -= quantum;
                current_time += quantum;
            }
        } else if (processes[current_process].burst_time == 0) {
            completed_processes++;
        }

        if (current_process == MAX_PROCESSES - 1) {
            current_process = 0;
        } else {
            current_process++;
        }
    }
}

int main() {
    srand(time(NULL));

    Process processes[MAX_PROCESSES];
    init_processes(processes);

    printf("Initial process list:\n");
    print_processes(processes);

    execute_processes(processes, 2);

    printf("\nFinal process list:\n");
    print_processes(processes);

    return 0;
}