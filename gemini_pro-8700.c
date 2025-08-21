//GEMINI-pro DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: surprised
#include <stdio.h>
#include <stdlib.h>

#define MAX_PROCESSES 10

typedef struct process {
    int pid;
    int arrival_time;
    int burst_time;
    int remaining_time;
    int priority;
} process;

void fcfs(process processes[], int n) {
    int current_time = 0;
    int completed = 0;

    while (completed < n) {
        for (int i = 0; i < n; i++) {
            if (processes[i].arrival_time <= current_time && processes[i].remaining_time > 0) {
                processes[i].remaining_time--;
                if (processes[i].remaining_time == 0) {
                    completed++;
                    printf("Process %d completed at time %d\n", processes[i].pid, current_time);
                }
            }
        }
        current_time++;
    }
}

void sjf(process processes[], int n) {
    int current_time = 0;
    int completed = 0;

    while (completed < n) {
        int shortest_remaining_time = -1;
        int shortest_remaining_time_index = -1;

        for (int i = 0; i < n; i++) {
            if (processes[i].arrival_time <= current_time && processes[i].remaining_time > 0) {
                if (shortest_remaining_time == -1 || processes[i].remaining_time < shortest_remaining_time) {
                    shortest_remaining_time = processes[i].remaining_time;
                    shortest_remaining_time_index = i;
                }
            }
        }

        if (shortest_remaining_time_index != -1) {
            processes[shortest_remaining_time_index].remaining_time--;
            if (processes[shortest_remaining_time_index].remaining_time == 0) {
                completed++;
                printf("Process %d completed at time %d\n", processes[shortest_remaining_time_index].pid, current_time);
            }
        }
        current_time++;
    }
}

void priority(process processes[], int n) {
    int current_time = 0;
    int completed = 0;

    while (completed < n) {
        int highest_priority = -1;
        int highest_priority_index = -1;

        for (int i = 0; i < n; i++) {
            if (processes[i].arrival_time <= current_time && processes[i].remaining_time > 0) {
                if (highest_priority == -1 || processes[i].priority > highest_priority) {
                    highest_priority = processes[i].priority;
                    highest_priority_index = i;
                }
            }
        }

        if (highest_priority_index != -1) {
            processes[highest_priority_index].remaining_time--;
            if (processes[highest_priority_index].remaining_time == 0) {
                completed++;
                printf("Process %d completed at time %d\n", processes[highest_priority_index].pid, current_time);
            }
        }
        current_time++;
    }
}

int main() {
    process processes[] = {
        {1, 0, 5, 5, 1},
        {2, 1, 3, 3, 2},
        {3, 2, 4, 4, 3},
        {4, 4, 2, 2, 4},
        {5, 5, 1, 1, 5}
    };

    int n = sizeof(processes) / sizeof(processes[0]);

    printf("FCFS Scheduling:\n");
    fcfs(processes, n);
    printf("\nSJF Scheduling:\n");
    sjf(processes, n);
    printf("\nPriority Scheduling:\n");
    priority(processes, n);

    return 0;
}