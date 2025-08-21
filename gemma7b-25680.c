//Gemma-7B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PROCESSES 5

typedef struct Process {
    int process_id;
    int arrival_time;
    int service_time;
    int waiting_time;
    int turnaround_time;
} Process;

Process processes[MAX_PROCESSES];

void schedule() {
    int current_time = 0;
    int completed = 0;

    for (int i = 0; i < MAX_PROCESSES; i++) {
        if (processes[i].arrival_time <= current_time && processes[i].service_time > 0) {
            processes[i].waiting_time++;
            processes[i].service_time--;
            current_time++;

            if (processes[i].service_time == 0) {
                completed++;
                processes[i].turnaround_time = current_time - processes[i].arrival_time;
            }
        }
    }

    printf("Number of completed processes: %d\n", completed);
    for (int i = 0; i < MAX_PROCESSES; i++) {
        printf("Process ID: %d, Waiting Time: %d, Turnaround Time: %d\n", processes[i].process_id, processes[i].waiting_time, processes[i].turnaround_time);
    }
}

int main() {
    time_t t;
    srand(time(&t));

    for (int i = 0; i < MAX_PROCESSES; i++) {
        processes[i].process_id = i + 1;
        processes[i].arrival_time = rand() % 10;
        processes[i].service_time = rand() % 5;
    }

    schedule();

    return 0;
}