//Gemma-7B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PROCESSES 5
#define MAX_TIME 10

struct process {
    int id;
    int arrival_time;
    int burst_time;
    int remaining_time;
    int status;
};

void schedule() {
    int i, j, current_time = 0, quantum = 0;
    struct process processes[MAX_PROCESSES];

    // Initialize processes
    for (i = 0; i < MAX_PROCESSES; i++) {
        processes[i].id = i + 1;
        processes[i].arrival_time = rand() % MAX_TIME;
        processes[i].burst_time = rand() % MAX_TIME;
        processes[i].remaining_time = processes[i].burst_time;
        processes[i].status = 0;
    }

    // Round robin scheduling
    while (!processes[MAX_PROCESSES - 1].status) {
        for (i = 0; i < MAX_PROCESSES; i++) {
            if (processes[i].status == 0 && processes[i].arrival_time <= current_time) {
                processes[i].status = 1;
                quantum++;
                current_time += processes[i].burst_time;
                processes[i].remaining_time = 0;
            }
        }

        // Yield process if quantum is full
        if (quantum == MAX_PROCESSES) {
            current_time++;
            quantum = 0;
        }
    }

    // Print results
    printf("Process ID\tArrival Time\tBurst Time\tRemaining Time\tStatus\n");
    for (i = 0; i < MAX_PROCESSES; i++) {
        printf("%d\t%d\t%d\t%d\t%s\n", processes[i].id, processes[i].arrival_time, processes[i].burst_time, processes[i].remaining_time, processes[i].status);
    }
}

int main() {
    schedule();
    return 0;
}