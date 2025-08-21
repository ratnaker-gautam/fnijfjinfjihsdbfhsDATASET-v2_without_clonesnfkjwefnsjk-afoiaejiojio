//Falcon-180B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PROCESSES 100

struct process {
    int id;
    int burst_time;
    int waiting_time;
    int turnaround_time;
};

int main() {
    int i, j, n, max_bt = 0, max_wt = 0, max_tat = 0, sum_wt = 0, sum_tat = 0;
    int quantum = 2; // Time quantum
    struct process process_table[MAX_PROCESSES];

    // Initialize all processes
    for (i = 0; i < MAX_PROCESSES; i++) {
        process_table[i].id = i + 1;
        process_table[i].burst_time = rand() % 11 + 1; // Random burst time between 1 and 10
        process_table[i].waiting_time = 0;
        process_table[i].turnaround_time = 0;
    }

    // Sort the processes in non-decreasing order of burst time
    for (i = 0; i < MAX_PROCESSES - 1; i++) {
        for (j = i + 1; j < MAX_PROCESSES; j++) {
            if (process_table[i].burst_time > process_table[j].burst_time) {
                struct process temp = process_table[i];
                process_table[i] = process_table[j];
                process_table[j] = temp;
            }
        }
    }

    // Calculate the maximum burst time
    for (i = 0; i < MAX_PROCESSES; i++) {
        if (process_table[i].burst_time > max_bt) {
            max_bt = process_table[i].burst_time;
        }
    }

    // Execute each process
    for (i = 0; i < MAX_PROCESSES; i++) {
        if (process_table[i].burst_time <= quantum) {
            process_table[i].turnaround_time = process_table[i].burst_time;
            process_table[i].waiting_time = 0;
        } else {
            int cycles = process_table[i].burst_time / quantum;
            process_table[i].turnaround_time = cycles * quantum;
            for (j = 0; j < cycles - 1; j++) {
                sum_wt += quantum;
            }
            process_table[i].waiting_time = sum_wt;
            sum_wt = 0;
        }
        sum_tat += process_table[i].turnaround_time;
    }

    // Print the results
    printf("Process ID\tBurst Time\tWaiting Time\tTurnaround Time\n");
    for (i = 0; i < MAX_PROCESSES; i++) {
        printf("%d\t\t%d\t\t%d\t\t%d\n", process_table[i].id, process_table[i].burst_time, process_table[i].waiting_time, process_table[i].turnaround_time);
    }

    printf("\nAverage waiting time: %.2f\n", (float) sum_wt / MAX_PROCESSES);
    printf("Average turnaround time: %.2f\n", (float) sum_tat / MAX_PROCESSES);

    return 0;
}