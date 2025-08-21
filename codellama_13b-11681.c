//Code Llama-13B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: scientific
/*
 * CPU Scheduling Algorithm: Shortest Job First (SJF)
 *
 * Author: John Doe
 * Date: 2023-03-10
 *
 * Description: This program implements the Shortest Job First (SJF) algorithm for CPU scheduling.
 */

#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <time.h>

#define MAX_PROCESSES 10
#define MAX_BURST_TIME 100

typedef struct {
    int id;
    int burst_time;
    int arrival_time;
    int start_time;
    int finish_time;
    int turnaround_time;
    int waiting_time;
} Process;

void print_processes(Process *processes, int num_processes) {
    printf("Process ID\tBurst Time\tArrival Time\tStart Time\tFinish Time\tTurnaround Time\tWaiting Time\n");
    for (int i = 0; i < num_processes; i++) {
        printf("%d\t\t%d\t\t%d\t\t%d\t\t%d\t\t%d\t\t%d\n", processes[i].id, processes[i].burst_time, processes[i].arrival_time, processes[i].start_time, processes[i].finish_time, processes[i].turnaround_time, processes[i].waiting_time);
    }
}

void sort_processes(Process *processes, int num_processes) {
    for (int i = 0; i < num_processes; i++) {
        for (int j = i + 1; j < num_processes; j++) {
            if (processes[i].burst_time > processes[j].burst_time) {
                Process temp = processes[i];
                processes[i] = processes[j];
                processes[j] = temp;
            }
        }
    }
}

void run_sjf(Process *processes, int num_processes) {
    int current_time = 0;
    for (int i = 0; i < num_processes; i++) {
        while (processes[i].burst_time > 0) {
            processes[i].start_time = current_time;
            current_time += processes[i].burst_time;
            processes[i].finish_time = current_time;
            processes[i].turnaround_time = processes[i].finish_time - processes[i].arrival_time;
            processes[i].waiting_time = processes[i].turnaround_time - processes[i].burst_time;
            processes[i].burst_time = 0;
        }
    }
}

int main() {
    srand(time(NULL));

    int num_processes = 5;
    Process processes[num_processes];

    for (int i = 0; i < num_processes; i++) {
        processes[i].id = i + 1;
        processes[i].arrival_time = rand() % 10;
        processes[i].burst_time = rand() % 10;
        processes[i].start_time = 0;
        processes[i].finish_time = 0;
        processes[i].turnaround_time = 0;
        processes[i].waiting_time = 0;
    }

    print_processes(processes, num_processes);

    sort_processes(processes, num_processes);

    run_sjf(processes, num_processes);

    print_processes(processes, num_processes);

    return 0;
}