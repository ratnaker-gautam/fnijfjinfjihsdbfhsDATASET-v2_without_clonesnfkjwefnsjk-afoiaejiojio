//Falcon-180B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>

#define MAX_PROCESSES 10
#define PRIORITY_LOW 1
#define PRIORITY_HIGH 2

struct process {
    int id;
    int priority;
    int burst_time;
    int waiting_time;
    int turnaround_time;
};

void *runner(void *param);

int main() {
    int num_processes = 5;
    struct process processes[MAX_PROCESSES];

    srand(time(NULL));
    for (int i = 0; i < num_processes; i++) {
        processes[i].id = i + 1;
        processes[i].priority = rand() % 2? PRIORITY_LOW : PRIORITY_HIGH;
        processes[i].burst_time = rand() % 10 + 1;
    }

    pthread_t threads[num_processes];

    for (int i = 0; i < num_processes; i++) {
        pthread_create(&threads[i], NULL, runner, &processes[i]);
    }

    for (int i = 0; i < num_processes; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}

void *runner(void *param) {
    struct process *process = param;

    printf("Process %d started\n", process->id);
    sleep(process->burst_time);
    printf("Process %d finished\n", process->id);

    return NULL;
}