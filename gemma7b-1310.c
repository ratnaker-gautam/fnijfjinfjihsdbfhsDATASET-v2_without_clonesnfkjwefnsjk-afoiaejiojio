//Gemma-7B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PROCESSES 5
#define MAX_SCHEDULE_SIZE 10

typedef struct Process {
    int process_id;
    char name[20];
    int burst_time;
    int waiting_time;
    int turnaround_time;
} Process;

void roundrobin(Process processes[], int num_processes) {
    int current_process = 0;
    int time_quantum = 5;
    int completed = 0;

    while (!completed) {
        for (int i = 0; i < num_processes; i++) {
            if (processes[i].burst_time > 0) {
                processes[i].waiting_time++;
                processes[current_process].burst_time--;

                if (processes[i].burst_time == 0) {
                    completed = 1;
                    processes[i].turnaround_time = processes[i].waiting_time + processes[i].burst_time;
                }

                current_process = (current_process + 1) % num_processes;
            }
        }

        time_quantum--;
        if (time_quantum == 0) {
            time_quantum = 5;
            current_process = 0;
        }
    }
}

int main() {
    Process processes[MAX_PROCESSES] = {
        {1, "Process A", 8, 0, 0},
        {2, "Process B", 10, 0, 0},
        {3, "Process C", 6, 0, 0},
        {4, "Process D", 4, 0, 0},
        {5, "Process E", 2, 0, 0}
    };

    roundrobin(processes, 5);

    printf("Process ID\tName\tBurst Time\tWaiting Time\tTurnaround Time\n");
    for (int i = 0; i < MAX_PROCESSES; i++) {
        printf("%d\t%s\t%d\t%d\t%d\n", processes[i].process_id, processes[i].name, processes[i].burst_time, processes[i].waiting_time, processes[i].turnaround_time);
    }

    return 0;
}