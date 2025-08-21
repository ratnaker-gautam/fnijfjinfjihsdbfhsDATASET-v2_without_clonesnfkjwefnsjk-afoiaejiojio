//Falcon2-11B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <sys/time.h>

#define MAX_PROCESS 10
#define TIME_SLICE 10 // in milliseconds

typedef struct {
    int pid;
    int arrival_time;
    int burst_time;
    int waiting_time;
    int turnaround_time;
    int priority;
} Process;

void round_robin_schedule(Process* process, int n) {
    int total_time_slice = TIME_SLICE * n;
    int curr_time = 0;
    int curr_process = 0;

    while (curr_time < total_time_slice) {
        // Check if any process is ready
        int ready_processes = 0;
        for (int i = 0; i < n; i++) {
            if (process[i].waiting_time == 0 && process[i].burst_time == 0) {
                ready_processes++;
            }
        }

        if (ready_processes > 0) {
            // Select the process with minimum burst time
            int min_burst_time = process[0].burst_time;
            int min_process_index = 0;
            for (int i = 0; i < n; i++) {
                if (process[i].burst_time < min_burst_time) {
                    min_burst_time = process[i].burst_time;
                    min_process_index = i;
                }
            }

            // Run the selected process
            process[min_process_index].burst_time -= TIME_SLICE;
            curr_time += TIME_SLICE;

            // Calculate waiting time and turnaround time for the selected process
            process[min_process_index].waiting_time = process[min_process_index].burst_time;
            process[min_process_index].turnaround_time = process[min_process_index].waiting_time + process[min_process_index].burst_time;
        }

        // Update the ready queue
        for (int i = 0; i < n; i++) {
            if (process[i].waiting_time > 0) {
                process[i].waiting_time--;
            }
            if (process[i].burst_time > 0) {
                process[i].burst_time--;
            }
            if (process[i].waiting_time == 0 && process[i].burst_time == 0) {
                ready_processes--;
            }
        }

        // Check if the time slice is over
        if (curr_time == total_time_slice) {
            curr_time = 0;
            curr_process = 0;
        }
    }
}

int main() {
    Process process[MAX_PROCESS] = {
        {1, 100, 200, 100, 300, 1},
        {2, 200, 150, 50, 250, 2},
        {3, 150, 100, 50, 200, 3},
        {4, 100, 50, 0, 150, 4},
        {5, 50, 50, 0, 100, 5},
        {6, 150, 50, 50, 200, 6},
        {7, 50, 100, 0, 150, 7},
        {8, 200, 50, 50, 250, 8},
        {9, 100, 150, 50, 250, 9},
        {10, 50, 100, 0, 150, 10},
    };

    int n = sizeof(process) / sizeof(Process);

    printf("Process ID\tArrival Time\tBurst Time\tWaiting Time\tTurnaround Time\n");
    printf("----------------\t----------\t----------\t----------\t-----------\n");

    for (int i = 0; i < n; i++) {
        printf("%2d\t%3d\t%3d\t%3d\t%3d\n", i + 1, process[i].arrival_time, process[i].burst_time, process[i].waiting_time, process[i].turnaround_time);
    }

    round_robin_schedule(process, n);

    printf("\nProcess ID\tArrival Time\tBurst Time\tWaiting Time\tTurnaround Time\n");
    printf("----------------\t----------\t----------\t----------\t-----------\n");

    for (int i = 0; i < n; i++) {
        printf("%2d\t%3d\t%3d\t%3d\t%3d\n", i + 1, process[i].arrival_time, process[i].burst_time, process[i].waiting_time, process[i].turnaround_time);
    }

    return 0;
}