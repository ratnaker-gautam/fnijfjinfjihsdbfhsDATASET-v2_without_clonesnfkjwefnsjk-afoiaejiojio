//Falcon-180B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define MAX_PROCESS 5
#define MAX_PROCESS_NAME 10
#define MAX_PROCESS_PRIORITY 10
#define MAX_PROCESS_BURST_TIME 100

typedef struct process {
    int id;
    char name[MAX_PROCESS_NAME];
    int priority;
    int burst_time;
    int waiting_time;
    int turnaround_time;
    int start_time;
    int end_time;
} Process;

void *runner(void *arg) {
    int i, j;
    Process *processes = (Process *) arg;

    for (i = 0; i < MAX_PROCESS; i++) {
        for (j = 0; j < MAX_PROCESS; j++) {
            if (processes[i].id == processes[j].id) {
                processes[i].start_time = processes[j].start_time;
                processes[i].end_time = processes[j].end_time;
                break;
            }
        }
    }

    printf("Process ID\tName\tPriority\tBurst Time\tWaiting Time\tTurnaround Time\tStart Time\tEnd Time\n");

    for (i = 0; i < MAX_PROCESS; i++) {
        printf("%d\t%s\t%d\t%d\t%d\t%d\t%d\t%d\n", processes[i].id, processes[i].name, processes[i].priority, processes[i].burst_time, processes[i].waiting_time, processes[i].turnaround_time, processes[i].start_time, processes[i].end_time);
    }

    return NULL;
}

int main() {
    int i;
    pthread_t threads[MAX_PROCESS];
    Process processes[MAX_PROCESS];

    for (i = 0; i < MAX_PROCESS; i++) {
        sprintf(processes[i].name, "Process %d", i + 1);
        processes[i].id = i + 1;
        processes[i].priority = i + 1;
        processes[i].burst_time = (i + 1) * 10;
        processes[i].waiting_time = 0;
        processes[i].turnaround_time = 0;
        processes[i].start_time = 0;
        processes[i].end_time = 0;
    }

    for (i = 0; i < MAX_PROCESS; i++) {
        pthread_create(&threads[i], NULL, runner, (void *) &processes[i]);
    }

    for (i = 0; i < MAX_PROCESS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}