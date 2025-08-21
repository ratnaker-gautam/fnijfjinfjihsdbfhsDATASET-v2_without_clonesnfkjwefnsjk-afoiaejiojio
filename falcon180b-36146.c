//Falcon-180B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: happy
#include <stdio.h>
#include <stdlib.h>

#define MAX_PROCESSES 10
#define MAX_PROCESS_NAME_LENGTH 10

typedef struct {
    int id;
    char name[MAX_PROCESS_NAME_LENGTH];
    int burst_time;
    int waiting_time;
    int turnaround_time;
} Process;

void print_processes(Process *processes, int num_processes) {
    for (int i = 0; i < num_processes; i++) {
        printf("PID: %d, Name: %s, Burst time: %d\n", processes[i].id, processes[i].name, processes[i].burst_time);
    }
}

int main() {
    // Initialize the processes
    Process processes[MAX_PROCESSES] = {
        {1, "A", 5},
        {2, "B", 3},
        {3, "C", 8},
        {4, "D", 2},
        {5, "E", 6},
        {6, "F", 4},
        {7, "G", 1},
        {8, "H", 9},
        {9, "I", 7},
        {10, "J", 10}
    };

    int num_processes = sizeof(processes) / sizeof(Process);

    printf("Original order of processes:\n");
    print_processes(processes, num_processes);

    // Sort the processes by burst time
    for (int i = 0; i < num_processes - 1; i++) {
        for (int j = i + 1; j < num_processes; j++) {
            if (processes[i].burst_time > processes[j].burst_time) {
                Process temp = processes[i];
                processes[i] = processes[j];
                processes[j] = temp;
            }
        }
    }

    printf("\nProcesses sorted by burst time:\n");
    print_processes(processes, num_processes);

    // Execute the processes
    int current_time = 0;
    int completed_processes = 0;
    while (completed_processes < num_processes) {
        int shortest_remaining_time = MAX_PROCESS_NAME_LENGTH;
        int shortest_process_index = -1;

        for (int i = 0; i < num_processes; i++) {
            if (processes[i].burst_time > current_time && processes[i].burst_time - current_time < shortest_remaining_time) {
                shortest_remaining_time = processes[i].burst_time - current_time;
                shortest_process_index = i;
            }
        }

        if (shortest_process_index == -1) {
            current_time++;
        } else {
            processes[shortest_process_index].burst_time--;
            current_time++;

            if (processes[shortest_process_index].burst_time == 0) {
                completed_processes++;
            }
        }
    }

    printf("\n\nCompleted processes:\n");
    for (int i = 0; i < num_processes; i++) {
        if (processes[i].burst_time == 0) {
            printf("PID: %d, Name: %s, Burst time: %d\n", processes[i].id, processes[i].name, processes[i].burst_time);
        }
    }

    return 0;
}