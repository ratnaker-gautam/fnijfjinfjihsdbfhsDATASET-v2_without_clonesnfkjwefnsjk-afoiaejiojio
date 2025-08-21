//Falcon-180B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>

#define NUM_PROCESSES 5
#define MAX_PRIORITY 10
#define MIN_PRIORITY 1
#define TIME_QUANTUM 2

struct process {
    int id;
    int priority;
    int burst_time;
    int waiting_time;
    int turnaround_time;
};

void *runner(void *param);

int main() {
    struct process processes[NUM_PROCESSES];
    int i;

    srand(time(NULL));

    for (i = 0; i < NUM_PROCESSES; i++) {
        processes[i].id = i + 1;
        processes[i].priority = rand() % (MAX_PRIORITY - MIN_PRIORITY + 1) + MIN_PRIORITY;
        processes[i].burst_time = rand() % 10 + 1;
    }

    for (i = 0; i < NUM_PROCESSES; i++) {
        printf("Process %d has burst time %d\n", processes[i].id, processes[i].burst_time);
    }

    pthread_t threads[NUM_PROCESSES];

    for (i = 0; i < NUM_PROCESSES; i++) {
        pthread_create(&threads[i], NULL, runner, &processes[i]);
        printf("Process %d started\n", processes[i].id);
    }

    for (i = 0; i < NUM_PROCESSES; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}

void *runner(void *param) {
    struct process *process = param;

    sleep(process->burst_time / TIME_QUANTUM);

    printf("Process %d completed\n", process->id);

    return NULL;
}