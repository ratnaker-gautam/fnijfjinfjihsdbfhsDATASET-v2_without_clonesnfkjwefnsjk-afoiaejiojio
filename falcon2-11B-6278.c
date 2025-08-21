//Falcon2-11B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PROCESSES 10
#define TIME_INTERVAL 1

struct process {
    int id;
    int arrival_time;
    int burst_time;
    int current_burst_time;
};

struct process processes[MAX_PROCESSES];

void init_processes() {
    for (int i = 0; i < MAX_PROCESSES; i++) {
        processes[i].id = i + 1;
        processes[i].arrival_time = 0;
        processes[i].burst_time = 1;
        processes[i].current_burst_time = 0;
    }
}

void print_processes() {
    for (int i = 0; i < MAX_PROCESSES; i++) {
        printf("%d %d %d\n", processes[i].id, processes[i].arrival_time, processes[i].burst_time);
    }
}

int main() {
    init_processes();
    print_processes();

    // Simulate some processes arriving at different times
    srand(time(NULL));
    for (int i = 0; i < 10; i++) {
        int arrival_time = rand() % 1000;
        int burst_time = rand() % 1000;
        processes[i].arrival_time = arrival_time;
        processes[i].burst_time = burst_time;
    }

    // Print the updated processes
    print_processes();

    // Implement the Round Robin scheduling algorithm
    int current_time = 0;
    int next_time = TIME_INTERVAL;
    int time_left = TIME_INTERVAL;

    for (int i = 0; i < MAX_PROCESSES; i++) {
        if (current_time >= processes[i].arrival_time) {
            // Process i has arrived
            time_left = processes[i].burst_time;
            while (time_left > 0) {
                // Update the current time
                current_time += TIME_INTERVAL;
                time_left -= TIME_INTERVAL;

                // Update the current process
                int next_process = (i + 1) % MAX_PROCESSES;
                if (current_time >= processes[next_process].arrival_time) {
                    time_left = processes[next_process].burst_time;
                    next_time = current_time + TIME_INTERVAL;
                }
            }
        }
    }

    // Print the final state
    printf("Final state:\n");
    print_processes();

    return 0;
}