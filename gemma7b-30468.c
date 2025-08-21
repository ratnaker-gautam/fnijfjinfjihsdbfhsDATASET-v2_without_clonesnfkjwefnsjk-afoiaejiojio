//Gemma-7B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>

#define MAX_PROCESSES 5

struct Process {
    int process_id;
    int arrival_time;
    int execution_time;
    int remaining_time;
    int status;
};

void schedule_processes(struct Process processes[]) {
    int i, j, current_time = 0, completed = 0;
    processes[0].remaining_time = processes[0].execution_time;
    processes[0].status = 1;

    while (!completed) {
        for (i = 0; i < MAX_PROCESSES; i++) {
            if (processes[i].status == 0 && processes[i].arrival_time <= current_time) {
                processes[i].remaining_time = processes[i].execution_time;
                processes[i].status = 1;
            }
        }

        for (j = 0; j < MAX_PROCESSES; j++) {
            if (processes[j].remaining_time > 0) {
                processes[j].remaining_time--;
            } else {
                processes[j].status = 2;
                completed++;
            }
        }

        current_time++;
    }
}

int main() {
    struct Process processes[MAX_PROCESSES] = {
        {1, 0, 5, 5, 0},
        {2, 2, 4, 4, 0},
        {3, 4, 3, 3, 0},
        {4, 6, 2, 2, 0},
        {5, 8, 1, 1, 0}
    };

    schedule_processes(processes);

    for (int i = 0; i < MAX_PROCESSES; i++) {
        printf("Process %d completed at time %d\n", processes[i].process_id, processes[i].status);
    }

    return 0;
}