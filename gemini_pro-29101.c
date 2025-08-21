//GEMINI-pro DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <stdbool.h>

#define NO_OF_PROCESSES 10
#define TIME_QUANTA 2

typedef struct {
    int arrival_time;
    int burst_time;
} Process;

Process processes[NO_OF_PROCESSES] = {
    {0, 4},
    {1, 2},
    {2, 6},
    {3, 1},
    {4, 2},
    {5, 5},
    {6, 3},
    {7, 7},
    {8, 9},
    {9, 3}
};

int main() {
    int current_time = 0;
    int completed_processes = 0;
    int total_waiting_time = 0;
    int total_turnaround_time = 0;

    bool process_completed[NO_OF_PROCESSES];
    for (int i = 0; i < NO_OF_PROCESSES; i++) {
        process_completed[i] = false;
    }

    while (completed_processes < NO_OF_PROCESSES) {
        int next_process = -1;
        int min_arrival_time = INT_MAX;

        // Find the next process to execute
        for (int i = 0; i < NO_OF_PROCESSES; i++) {
            if (!process_completed[i] && processes[i].arrival_time <= current_time) {
                if (processes[i].arrival_time < min_arrival_time) {
                    min_arrival_time = processes[i].arrival_time;
                    next_process = i;
                }
            }
        }

        // Execute the next process
        if (next_process != -1) {
            if (processes[next_process].burst_time <= TIME_QUANTA) {
                current_time += processes[next_process].burst_time;
                processes[next_process].burst_time = 0;
                total_waiting_time += (current_time - processes[next_process].arrival_time - processes[next_process].burst_time);
                total_turnaround_time += (current_time - processes[next_process].arrival_time);
                process_completed[next_process] = true;
                completed_processes++;
            } else {
                current_time += TIME_QUANTA;
                processes[next_process].burst_time -= TIME_QUANTA;
            }
        } else {
            current_time++;
        }
    }

    printf("Average waiting time: %f\n", (double)total_waiting_time / NO_OF_PROCESSES);
    printf("Average turnaround time: %f\n", (double)total_turnaround_time / NO_OF_PROCESSES);

    return 0;
}