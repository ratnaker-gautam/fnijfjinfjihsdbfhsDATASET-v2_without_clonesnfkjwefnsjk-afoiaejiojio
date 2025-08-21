//Falcon-180B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PROCESSES 10
#define MAX_PROCESS_NAME 20

typedef struct {
    int id;
    char name[MAX_PROCESS_NAME];
    int burst_time;
    int waiting_time;
    int turnaround_time;
} Process;

void add_process(Process *processes, int num_processes, char *name, int burst_time) {
    for (int i = 0; i < num_processes; i++) {
        if (processes[i].name[0] == '\0') {
            strcpy(processes[i].name, name);
            processes[i].id = i + 1;
            processes[i].burst_time = burst_time;
            return;
        }
    }
    printf("Error: Maximum number of processes reached.\n");
}

void print_processes(Process *processes, int num_processes) {
    printf("Process ID\tProcess Name\tBurst Time\tWaiting Time\tTurnaround Time\n");
    for (int i = 0; i < num_processes; i++) {
        if (processes[i].name[0]!= '\0') {
            printf("%d\t%s\t\t%d\t\t%d\t\t%d\n", processes[i].id, processes[i].name, processes[i].burst_time, processes[i].waiting_time, processes[i].turnaround_time);
        }
    }
}

int main() {
    Process processes[MAX_PROCESSES];
    int num_processes = 0;

    add_process(processes, num_processes, "Process 1", 5);
    add_process(processes, num_processes, "Process 2", 3);
    add_process(processes, num_processes, "Process 3", 8);

    int quantum = 2;
    int current_time = 0;
    int completed_processes = 0;
    int total_waiting_time = 0;
    int total_turnaround_time = 0;

    while (completed_processes < num_processes) {
        int i;
        for (i = 0; i < num_processes; i++) {
            if (processes[i].name[0]!= '\0' && processes[i].burst_time > current_time) {
                if (current_time >= processes[i].burst_time) {
                    processes[i].burst_time = 0;
                    completed_processes++;
                } else {
                    processes[i].burst_time -= quantum;
                    current_time += quantum;
                }
            }
        }

        if (completed_processes < num_processes) {
            printf("CPU is idle.\n");
            current_time++;
        }
    }

    print_processes(processes, num_processes);

    return 0;
}