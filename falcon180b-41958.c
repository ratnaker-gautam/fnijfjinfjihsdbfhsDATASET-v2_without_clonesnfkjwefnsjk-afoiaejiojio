//Falcon-180B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sched.h>

#define NUM_PROCESSES 5

struct process {
    int pid;
    int priority;
    int burst_time;
    int waiting_time;
    int turnaround_time;
};

void print_processes(struct process processes[]) {
    int i;
    for(i=0; i<NUM_PROCESSES; i++) {
        printf("Process %d: Priority %d, Burst Time %d, Waiting Time %d, Turnaround Time %d\n", processes[i].pid, processes[i].priority, processes[i].burst_time, processes[i].waiting_time, processes[i].turnaround_time);
    }
}

int main() {
    int i;
    struct process processes[NUM_PROCESSES];

    // Initialize processes
    for(i=0; i<NUM_PROCESSES; i++) {
        processes[i].pid = i+1;
        processes[i].priority = rand() % 100;
        processes[i].burst_time = rand() % 100;
    }

    // Print initial processes
    printf("Initial Processes:\n");
    print_processes(processes);

    // Round Robin Scheduling
    for(i=0; i<100; i++) {
        int completed_processes = 0;
        while(completed_processes < NUM_PROCESSES) {
            int min_burst_time = 1000;
            int min_index = -1;
            for(int j=0; j<NUM_PROCESSES; j++) {
                if(processes[j].burst_time > 0 && processes[j].burst_time <= min_burst_time) {
                    min_burst_time = processes[j].burst_time;
                    min_index = j;
                }
            }
            if(min_index!= -1) {
                processes[min_index].burst_time -= 1;
                if(processes[min_index].burst_time == 0) {
                    completed_processes++;
                }
            } else {
                break;
            }
        }
        printf("\nRound %d:\n", i+1);
        print_processes(processes);
    }

    // Print final processes
    printf("\nFinal Processes:\n");
    print_processes(processes);

    return 0;
}