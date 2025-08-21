//Falcon2-11B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

typedef struct {
    int priority;
    int arrival_time;
    int burst_time;
    int quantum;
    int state;
} task;

void* scheduler(void* arg) {
    task* task_array = (task*)arg;
    int i = 0;
    int next_arrival_time = 0;
    int next_burst_time = 0;
    int next_quantum = 0;
    int next_state = 0;
    int current_time = 0;

    while(1) {
        current_time = (current_time + 1) % (task_array[0].burst_time + task_array[0].quantum);

        if (task_array[0].state == 1) {
            next_arrival_time = task_array[0].arrival_time;
            next_burst_time = task_array[0].burst_time;
            next_quantum = task_array[0].quantum;
            next_state = task_array[0].state;
        } else if (task_array[0].state == 2) {
            next_arrival_time = current_time + task_array[0].burst_time;
            next_burst_time = task_array[0].burst_time;
            next_quantum = task_array[0].quantum;
            next_state = task_array[0].state;
        } else {
            next_arrival_time = current_time + task_array[0].burst_time;
            next_burst_time = task_array[0].burst_time;
            next_quantum = task_array[0].quantum;
            next_state = task_array[0].state;
        }

        if (next_arrival_time < next_burst_time && next_arrival_time < next_quantum) {
            next_state = 1;
        } else if (next_arrival_time > next_burst_time && next_arrival_time > next_quantum) {
            next_state = 2;
        }

        if (next_state == 1) {
            task_array[0].arrival_time = current_time;
            task_array[0].burst_time = next_burst_time;
            task_array[0].quantum = next_quantum;
            task_array[0].state = next_state;
            task_array[0].priority = task_array[0].priority + 1;
            task_array[0].priority = task_array[0].priority % 100;
            task_array[0].arrival_time = task_array[0].arrival_time + 1;
        } else if (next_state == 2) {
            task_array[0].burst_time = task_array[0].burst_time + 1;
            task_array[0].arrival_time = task_array[0].arrival_time + 1;
        } else {
            task_array[0].arrival_time = task_array[0].arrival_time + 1;
        }
    }
}

int main() {
    pthread_t thread;
    task task_array[5];

    task_array[0].priority = 1;
    task_array[0].arrival_time = 0;
    task_array[0].burst_time = 5;
    task_array[0].quantum = 1;
    task_array[0].state = 0;

    task_array[1].priority = 2;
    task_array[1].arrival_time = 0;
    task_array[1].burst_time = 7;
    task_array[1].quantum = 1;
    task_array[1].state = 0;

    task_array[2].priority = 3;
    task_array[2].arrival_time = 0;
    task_array[2].burst_time = 9;
    task_array[2].quantum = 1;
    task_array[2].state = 0;

    task_array[3].priority = 4;
    task_array[3].arrival_time = 0;
    task_array[3].burst_time = 11;
    task_array[3].quantum = 1;
    task_array[3].state = 0;

    task_array[4].priority = 5;
    task_array[4].arrival_time = 0;
    task_array[4].burst_time = 13;
    task_array[4].quantum = 1;
    task_array[4].state = 0;

    pthread_create(&thread, NULL, scheduler, (void*)task_array);
    pthread_join(thread, NULL);

    return 0;
}