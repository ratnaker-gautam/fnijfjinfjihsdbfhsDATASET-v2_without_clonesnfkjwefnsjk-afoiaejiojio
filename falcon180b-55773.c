//Falcon-180B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>

#define NUM_PROCESSES 5
#define MAX_PRIORITY 10
#define MIN_PRIORITY 1

struct process {
    int id;
    int priority;
    int burst_time;
    int remaining_time;
    int wait_time;
    int turnaround_time;
};

void *process(void *param) {
    struct process *p = (struct process *) param;

    printf("Process %d started with priority %d\n", p->id, p->priority);
    sleep(p->burst_time);
    printf("Process %d completed with turnaround time %d\n", p->id, p->turnaround_time);

    return NULL;
}

int compare_priority(const void *a, const void *b) {
    struct process *p1 = (struct process *) a;
    struct process *p2 = (struct process *) b;

    if (p1->priority > p2->priority) {
        return -1;
    } else if (p1->priority < p2->priority) {
        return 1;
    } else {
        return 0;
    }
}

int main() {
    struct process processes[NUM_PROCESSES];
    int i;

    srand(time(NULL));

    for (i = 0; i < NUM_PROCESSES; i++) {
        processes[i].id = i + 1;
        processes[i].priority = rand() % (MAX_PRIORITY - MIN_PRIORITY + 1) + MIN_PRIORITY;
        processes[i].burst_time = rand() % 10 + 1;
        processes[i].remaining_time = processes[i].burst_time;
        processes[i].wait_time = 0;
        processes[i].turnaround_time = 0;
    }

    qsort(processes, NUM_PROCESSES, sizeof(struct process), compare_priority);

    printf("Process ID\tPriority\tBurst Time\n");
    for (i = 0; i < NUM_PROCESSES; i++) {
        printf("%d\t\t%d\t\t%d\n", processes[i].id, processes[i].priority, processes[i].burst_time);
    }

    int j = 0;
    int completed_processes = 0;

    while (completed_processes < NUM_PROCESSES) {
        if (processes[j].remaining_time > 0) {
            pthread_t thread_id;
            pthread_create(&thread_id, NULL, process, (void *) &processes[j]);

            printf("Process %d is running...\n", processes[j].id);

            sleep(processes[j].remaining_time);

            printf("Process %d completed.\n", processes[j].id);

            pthread_join(thread_id, NULL);

            processes[j].wait_time += processes[j].burst_time;
            processes[j].turnaround_time = processes[j].wait_time + processes[j].burst_time;

            completed_processes++;
        } else {
            j++;
        }
    }

    return 0;
}