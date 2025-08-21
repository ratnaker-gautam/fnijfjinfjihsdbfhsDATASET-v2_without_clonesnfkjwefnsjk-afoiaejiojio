//Falcon-180B DATASET v1.0 Category: System boot optimizer ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define TRUE 1
#define FALSE 0

#define MAX_PROCESSES 100
#define MAX_PROCESS_NAME 20
#define MAX_PROCESS_PRIORITY 10
#define MAX_PROCESS_WAIT_TIME 1000

typedef struct process {
    char name[MAX_PROCESS_NAME];
    int priority;
    int wait_time;
} Process;

void init_processes(Process *processes, int num_processes) {
    for (int i = 0; i < num_processes; i++) {
        processes[i].wait_time = rand() % MAX_PROCESS_WAIT_TIME;
    }
}

int main() {
    srand(time(NULL));

    // Initialize processes
    Process processes[MAX_PROCESSES];
    init_processes(processes, MAX_PROCESSES);

    // Initialize ready queue
    int ready_queue[MAX_PROCESSES];
    int num_ready_processes = 0;

    // Initialize blocked queue
    int blocked_queue[MAX_PROCESSES];
    int num_blocked_processes = 0;

    // Main scheduling loop
    while (TRUE) {
        // Check if any processes have completed their wait time
        for (int i = 0; i < num_blocked_processes; i++) {
            if (processes[blocked_queue[i]].wait_time == 0) {
                ready_queue[num_ready_processes++] = blocked_queue[i];
                num_blocked_processes--;
                blocked_queue[i] = -1;
                processes[blocked_queue[i]].wait_time = rand() % MAX_PROCESS_WAIT_TIME;
            }
        }

        // Check if any processes are ready to run
        if (num_ready_processes > 0) {
            int highest_priority = -1;
            for (int i = 0; i < num_ready_processes; i++) {
                if (processes[ready_queue[i]].priority > processes[highest_priority].priority) {
                    highest_priority = ready_queue[i];
                }
            }
            printf("Running process %s with priority %d\n", processes[highest_priority].name, processes[highest_priority].priority);
            num_ready_processes--;
        } else {
            printf("No processes ready to run\n");
        }
    }

    return 0;
}