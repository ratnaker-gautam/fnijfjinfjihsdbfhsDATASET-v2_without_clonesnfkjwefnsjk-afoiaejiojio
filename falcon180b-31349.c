//Falcon-180B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>
#include <unistd.h>

#define NUM_OF_PROCESSES 10

struct process {
    int id;
    int burst_time;
    int waiting_time;
    int turnaround_time;
};

void *run_process(void *param) {
    struct process *process = (struct process *) param;
    int i;

    for (i = 0; i < process->burst_time; i++) {
        printf("Process %d is executing...\n", process->id);
        sleep(1);
    }

    return NULL;
}

int main() {
    int i;
    struct process processes[NUM_OF_PROCESSES];
    pthread_t threads[NUM_OF_PROCESSES];
    int quantum = 2; // Time slice for each process

    // Initialize processes
    for (i = 0; i < NUM_OF_PROCESSES; i++) {
        processes[i].id = i + 1;
        processes[i].burst_time = rand() % 10 + 1;
        processes[i].waiting_time = 0;
        processes[i].turnaround_time = 0;
    }

    // Create threads for each process
    for (i = 0; i < NUM_OF_PROCESSES; i++) {
        pthread_create(&threads[i], NULL, run_process, &processes[i]);
        printf("Process %d created.\n", processes[i].id);
    }

    // Execute processes using Round Robin scheduling algorithm
    for (i = 0; i < NUM_OF_PROCESSES; i++) {
        for (int j = 0; j < processes[i].burst_time; j++) {
            for (int k = 0; k < NUM_OF_PROCESSES; k++) {
                if (k!= i && processes[k].waiting_time > 0) {
                    processes[k].waiting_time--;
                } else if (k == i) {
                    processes[i].turnaround_time += quantum;
                    printf("Process %d is executing...\n", processes[i].id);
                    sleep(1);
                }
            }
        }
    }

    // Join threads
    for (i = 0; i < NUM_OF_PROCESSES; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}