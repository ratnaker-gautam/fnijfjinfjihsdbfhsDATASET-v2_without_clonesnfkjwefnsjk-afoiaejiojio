//Gemma-7B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PROCESS 10
#define MAX_TIME 100

typedef struct Process {
    int process_id;
    int arrival_time;
    int service_time;
    int remaining_time;
    int status;
} Process;

void scheduler(Process* processes) {
    int i, j, time = 0, quantum = 5;
    processes[0].status = 1;

    while (!processes[MAX_PROCESS - 1].status) {
        for (i = 0; i < MAX_PROCESS; i++) {
            if (processes[i].status && processes[i].remaining_time > 0) {
                processes[i].remaining_time--;
                time++;

                if (processes[i].remaining_time == 0) {
                    processes[i].status = 0;
                    printf("Process %d completed at time %d\n", processes[i].process_id, time);
                }
            }
        }

        if (time % quantum == 0) {
            printf("Time slice ends at time %d\n", time);
        }

        time++;
    }
}

int main() {
    Process processes[MAX_PROCESS];
    int i;

    for (i = 0; i < MAX_PROCESS; i++) {
        processes[i].process_id = i + 1;
        processes[i].arrival_time = rand() % MAX_TIME;
        processes[i].service_time = rand() % MAX_TIME;
        processes[i].remaining_time = processes[i].service_time;
        processes[i].status = 0;
    }

    scheduler(processes);

    return 0;
}