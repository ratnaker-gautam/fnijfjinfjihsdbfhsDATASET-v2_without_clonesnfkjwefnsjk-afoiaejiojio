//Code Llama-13B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: careful
// CPU Scheduling Algorithm: First Come First Serve (FCFS)

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PROCESSES 10

typedef struct {
    int id;
    int arrival_time;
    int burst_time;
    int completion_time;
    int turnaround_time;
    int waiting_time;
    int response_time;
} Process;

void fcfs(Process processes[], int num_processes) {
    int total_completion_time = 0;
    int total_turnaround_time = 0;
    int total_waiting_time = 0;
    int total_response_time = 0;

    for (int i = 0; i < num_processes; i++) {
        int arrival_time = processes[i].arrival_time;
        int burst_time = processes[i].burst_time;
        int completion_time = arrival_time + burst_time;
        int turnaround_time = completion_time - arrival_time;
        int waiting_time = turnaround_time - burst_time;
        int response_time = arrival_time;

        printf("Process %d:\n", processes[i].id);
        printf("  Arrival time: %d\n", processes[i].arrival_time);
        printf("  Burst time: %d\n", processes[i].burst_time);
        printf("  Completion time: %d\n", completion_time);
        printf("  Turnaround time: %d\n", turnaround_time);
        printf("  Waiting time: %d\n", waiting_time);
        printf("  Response time: %d\n", response_time);

        total_completion_time += completion_time;
        total_turnaround_time += turnaround_time;
        total_waiting_time += waiting_time;
        total_response_time += response_time;
    }

    printf("Average completion time: %d\n", total_completion_time / num_processes);
    printf("Average turnaround time: %d\n", total_turnaround_time / num_processes);
    printf("Average waiting time: %d\n", total_waiting_time / num_processes);
    printf("Average response time: %d\n", total_response_time / num_processes);
}

int main() {
    Process processes[MAX_PROCESSES] = {
        {1, 0, 5, 0, 0, 0, 0},
        {2, 1, 7, 0, 0, 0, 0},
        {3, 2, 3, 0, 0, 0, 0},
        {4, 3, 10, 0, 0, 0, 0},
        {5, 4, 2, 0, 0, 0, 0},
        {6, 5, 9, 0, 0, 0, 0},
        {7, 6, 1, 0, 0, 0, 0},
        {8, 7, 4, 0, 0, 0, 0},
        {9, 8, 6, 0, 0, 0, 0},
        {10, 9, 8, 0, 0, 0, 0}
    };

    fcfs(processes, MAX_PROCESSES);

    return 0;
}