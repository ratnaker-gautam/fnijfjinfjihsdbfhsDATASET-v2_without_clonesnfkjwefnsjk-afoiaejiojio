//Falcon-180B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PROCESSES 10
#define MAX_PRIORITIES 10
#define MAX_TIME_QUANTA 100

struct process {
    int id;
    int priority;
    int burst_time;
    int waiting_time;
    int turnaround_time;
};

void initialize_processes(struct process *processes) {
    int i;

    for(i=0; i<MAX_PROCESSES; i++) {
        processes[i].id = i+1;
        processes[i].priority = rand() % MAX_PRIORITIES + 1;
        processes[i].burst_time = rand() % MAX_TIME_QUANTA + 1;
        processes[i].waiting_time = 0;
        processes[i].turnaround_time = 0;
    }
}

int compare_priority(const void *a, const void *b) {
    struct process *p1 = (struct process *)a;
    struct process *p2 = (struct process *)b;

    if(p1->priority > p2->priority)
        return -1;
    else if(p1->priority < p2->priority)
        return 1;
    else
        return 0;
}

void execute_process(struct process *processes, int quantum) {
    int i;
    int completed_processes = 0;
    int current_time = 0;

    while(completed_processes < MAX_PROCESSES) {
        qsort(processes, MAX_PROCESSES, sizeof(struct process), compare_priority);

        for(i=0; i<MAX_PROCESSES; i++) {
            if(processes[i].burst_time > 0) {
                if(current_time >= processes[i].waiting_time) {
                    if(current_time + quantum >= processes[i].burst_time) {
                        processes[i].burst_time = 0;
                        processes[i].waiting_time = 0;
                        processes[i].turnaround_time = current_time + quantum - processes[i].burst_time;
                        completed_processes++;
                    }
                    else {
                        processes[i].burst_time -= quantum;
                        processes[i].waiting_time = 0;
                    }
                }
                else {
                    processes[i].waiting_time += quantum;
                }
            }
        }

        current_time += quantum;
    }
}

int main() {
    srand(time(NULL));
    struct process processes[MAX_PROCESSES];

    initialize_processes(processes);

    int quantum = 2;
    execute_process(processes, quantum);

    for(int i=0; i<MAX_PROCESSES; i++) {
        printf("Process %d: Priority %d, Burst Time %d, Waiting Time %d, Turnaround Time %d\n",
               processes[i].id, processes[i].priority, processes[i].burst_time, processes[i].waiting_time, processes[i].turnaround_time);
    }

    return 0;
}