//Falcon-180B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define MAX_PROCESSES 10
#define MAX_CPU_BURST 5
#define MAX_WAITING_TIME 10

struct process {
    int id;
    int burst_time;
    int waiting_time;
    int turnaround_time;
};

void *cpu_scheduler(void *arg) {
    struct process *processes = (struct process *) arg;

    int current_time = 0;
    int completed_processes = 0;

    while (completed_processes < MAX_PROCESSES) {
        int min_burst_time = MAX_CPU_BURST;
        int min_index = -1;

        for (int i = 0; i < MAX_PROCESSES; i++) {
            if (processes[i].burst_time > 0 && processes[i].burst_time <= min_burst_time) {
                min_burst_time = processes[i].burst_time;
                min_index = i;
            }
        }

        if (min_index!= -1) {
            processes[min_index].burst_time -= min_burst_time;

            if (processes[min_index].burst_time == 0) {
                completed_processes++;
            } else {
                processes[min_index].waiting_time += min_burst_time;
            }

            current_time += min_burst_time;
        } else {
            current_time++;
        }
    }

    pthread_exit(0);
}

int main() {
    struct process processes[MAX_PROCESSES];

    for (int i = 0; i < MAX_PROCESSES; i++) {
        processes[i].id = i + 1;
        processes[i].burst_time = rand() % (MAX_CPU_BURST * 2) + 1;
    }

    pthread_t thread_id;
    pthread_create(&thread_id, NULL, cpu_scheduler, (void *) processes);

    pthread_join(thread_id, NULL);

    for (int i = 0; i < MAX_PROCESSES; i++) {
        printf("Process %d: Burst Time = %d, Waiting Time = %d, Turnaround Time = %d\n", processes[i].id, processes[i].burst_time, processes[i].waiting_time, processes[i].waiting_time + processes[i].burst_time);
    }

    return 0;
}