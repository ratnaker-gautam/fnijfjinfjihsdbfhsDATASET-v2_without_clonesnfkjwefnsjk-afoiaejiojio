//Falcon-180B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PROCESSES 10
#define MAX_NAME_LEN 20
#define MAX_PRIORITY 10
#define MAX_BURST_TIME 100

typedef struct {
    int id;
    char name[MAX_NAME_LEN];
    int priority;
    int burst_time;
    int waiting_time;
    int turnaround_time;
} Process;

void init_processes(Process *processes) {
    int i;
    for (i = 0; i < MAX_PROCESSES; i++) {
        processes[i].id = i;
        sprintf(processes[i].name, "Process %d", i);
        processes[i].priority = rand() % MAX_PRIORITY;
        processes[i].burst_time = rand() % MAX_BURST_TIME;
    }
}

void cpu_scheduling(Process *processes, int num_processes) {
    int i, j, current_process = 0;
    int time_quantum = 2;
    int completed_processes = 0;

    printf("CPU Scheduling Algorithm:\n");
    printf("Time Quantum: %d\n", time_quantum);

    while (completed_processes < num_processes) {
        for (i = 0; i < num_processes; i++) {
            if (processes[i].waiting_time == 0 && processes[i].burst_time > 0) {
                current_process = i;
                break;
            }
        }

        if (current_process == -1) {
            for (i = 0; i < num_processes; i++) {
                if (processes[i].waiting_time == 0) {
                    current_process = i;
                    break;
                }
            }
        }

        if (current_process == -1) {
            printf("No process found.\n");
            break;
        }

        if (processes[current_process].burst_time <= time_quantum) {
            processes[current_process].burst_time = 0;
            processes[current_process].waiting_time += processes[current_process].burst_time;
            completed_processes++;
        } else {
            processes[current_process].burst_time -= time_quantum;
            processes[current_process].waiting_time += time_quantum;
        }

        printf("Process %d executed for %d time units.\n", current_process, time_quantum);

        for (j = 0; j < num_processes; j++) {
            if (processes[j].waiting_time == 0 && processes[j].priority > processes[current_process].priority) {
                current_process = j;
                break;
            }
        }
    }

    printf("All processes completed.\n");
}

int main() {
    Process processes[MAX_PROCESSES];
    int num_processes;

    srand(time(NULL));
    init_processes(processes);

    printf("Enter number of processes (1-%d): ", MAX_PROCESSES);
    scanf("%d", &num_processes);

    cpu_scheduling(processes, num_processes);

    return 0;
}