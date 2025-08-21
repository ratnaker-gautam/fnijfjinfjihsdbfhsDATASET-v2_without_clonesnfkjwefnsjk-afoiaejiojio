//Gemma-7B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PROCESS 5

typedef struct Process {
    int pid;
    char name[20];
    int burst_time;
    int waiting_time;
    int turnaround_time;
} Process;

void roundrobin(Process *processes, int quantum) {
    int i = 0;
    int time = 0;
    int completed = 0;

    while (!completed) {
        for (i = 0; i < MAX_PROCESS && processes[i].burst_time > 0; i++) {
            processes[i].waiting_time++;
            processes[i].burst_time--;
            time++;

            if (processes[i].burst_time == 0) {
                completed++;
                processes[i].turnaround_time = time - processes[i].waiting_time;
            }
        }

        if (time % quantum == 0) {
            printf("Time slice expired. Processes waiting: ");
            for (i = 0; i < MAX_PROCESS; i++) {
                if (processes[i].waiting_time > 0) {
                    printf("%s, ", processes[i].name);
                }
            }
            printf("\n");
        }
    }
}

int main() {
    Process processes[MAX_PROCESS];

    // Create processes
    processes[0].pid = 1;
    strcpy(processes[0].name, "Process A");
    processes[0].burst_time = 8;

    processes[1].pid = 2;
    strcpy(processes[1].name, "Process B");
    processes[1].burst_time = 12;

    processes[2].pid = 3;
    strcpy(processes[2].name, "Process C");
    processes[2].burst_time = 6;

    processes[3].pid = 4;
    strcpy(processes[3].name, "Process D");
    processes[3].burst_time = 10;

    processes[4].pid = 5;
    strcpy(processes[4].name, "Process E");
    processes[4].burst_time = 4;

    // Round Robin scheduling
    roundrobin(processes, 2);

    // Print results
    printf("Process Statistics:\n");
    for (int i = 0; i < MAX_PROCESS; i++) {
        printf("Process: %s\n", processes[i].name);
        printf("Waiting Time: %d\n", processes[i].waiting_time);
        printf("Turnaround Time: %d\n", processes[i].turnaround_time);
        printf("\n");
    }

    return 0;
}