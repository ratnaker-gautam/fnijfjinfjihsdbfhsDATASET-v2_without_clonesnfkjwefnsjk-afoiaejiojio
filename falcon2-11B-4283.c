//Falcon2-11B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>

// Function to perform round-robin scheduling
void roundRobinScheduling(int processes[], int process_count) {
    int i, turn;
    int cpu_time[process_count];

    for (i = 0; i < process_count; i++) {
        cpu_time[i] = processes[i];
    }

    while (1) {
        turn = 0;
        for (i = 0; i < process_count; i++) {
            if (turn == cpu_time[i]) {
                printf("Process %d gets CPU time\n", i + 1);
                break;
            }
            turn++;
        }
        if (i == process_count) {
            printf("No process to execute\n");
            break;
        }
    }
}

// Function to perform first-come first-served scheduling
void firstComeFirstServedScheduling(int processes[], int process_count) {
    int i;
    int cpu_time[process_count];

    for (i = 0; i < process_count; i++) {
        cpu_time[i] = processes[i];
    }

    while (1) {
        int max_time = 0;
        int max_process_index = -1;

        for (i = 0; i < process_count; i++) {
            if (cpu_time[i] > max_time) {
                max_time = cpu_time[i];
                max_process_index = i;
            }
        }
        printf("Process %d gets CPU time\n", max_process_index + 1);

        if (max_process_index == process_count - 1) {
            break;
        }

        for (i = 0; i < process_count; i++) {
            cpu_time[i] = processes[i];
        }
    }
}

// Function to perform short-term scheduling
void shortTermScheduling(int processes[], int process_count) {
    int i;
    int cpu_time[process_count];

    for (i = 0; i < process_count; i++) {
        cpu_time[i] = processes[i];
    }

    while (1) {
        int max_time = 0;
        int max_process_index = -1;

        for (i = 0; i < process_count; i++) {
            if (cpu_time[i] > max_time) {
                max_time = cpu_time[i];
                max_process_index = i;
            }
        }
        printf("Process %d gets CPU time\n", max_process_index + 1);

        if (max_process_index == process_count - 1) {
            break;
        }

        for (i = 0; i < process_count; i++) {
            cpu_time[i] = processes[i];
        }
    }
}

int main() {
    int processes[3] = {5, 10, 8};
    int process_count = sizeof(processes) / sizeof(processes[0]);

    roundRobinScheduling(processes, process_count);
    firstComeFirstServedScheduling(processes, process_count);
    shortTermScheduling(processes, process_count);

    return 0;
}