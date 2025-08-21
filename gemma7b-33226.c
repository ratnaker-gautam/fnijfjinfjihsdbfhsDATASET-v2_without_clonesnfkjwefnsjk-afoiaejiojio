//Gemma-7B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: happy
#include <stdio.h>
#include <stdlib.h>

#define MAX_PROCESS 5

typedef struct Process {
    int process_id;
    int arrival_time;
    int burst_time;
    int remaining_time;
} Process;

void roundrobin(Process processes[], int n) {
    int current_time = 0;
    int completed = 0;
    int i = 0;

    while (!completed) {
        for (i = 0; i < n; i++) {
            if (processes[i].remaining_time > 0 && processes[i].arrival_time <= current_time) {
                processes[i].remaining_time--;
                current_time++;

                if (processes[i].remaining_time == 0) {
                    completed++;
                }
            }
        }

        current_time++;
    }
}

int main() {
    Process processes[MAX_PROCESS] = {
        {1, 0, 5, 5},
        {2, 2, 4, 4},
        {3, 3, 3, 3},
        {4, 4, 2, 2},
        {5, 5, 1, 1}
    };

    roundrobin(processes, MAX_PROCESS);

    for (int i = 0; i < MAX_PROCESS; i++) {
        printf("Process %d completed at time %d\n", processes[i].process_id, processes[i].arrival_time + processes[i].burst_time);
    }

    return 0;
}