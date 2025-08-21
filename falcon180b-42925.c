//Falcon-180B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PROCESSES 10

typedef struct {
    int pid;
    int priority;
    int burst_time;
} process;

void add_process(process *queue, int *size, int pid, int priority, int burst_time) {
    if (*size >= MAX_PROCESSES) {
        printf("Queue is full!\n");
        return;
    }

    queue[*size].pid = pid;
    queue[*size].priority = priority;
    queue[*size].burst_time = burst_time;

    (*size)++;
}

int compare_priority(const void *a, const void *b) {
    process *p1 = (process *)a;
    process *p2 = (process *)b;

    if (p1->priority > p2->priority)
        return -1;
    else if (p1->priority < p2->priority)
        return 1;
    else
        return 0;
}

void execute_processes(process *queue, int *size) {
    int i;

    for (i = 0; i < *size; i++) {
        printf("Executing process %d with priority %d\n", queue[i].pid, queue[i].priority);
        fflush(stdout);
        sleep(queue[i].burst_time);
    }
}

void main() {
    process queue[MAX_PROCESSES];
    int size = 0;

    add_process(&queue, &size, 1, 2, 5);
    add_process(&queue, &size, 2, 1, 8);
    add_process(&queue, &size, 3, 3, 10);

    qsort(queue, size, sizeof(process), compare_priority);

    printf("Processes sorted by priority:\n");
    for (int i = 0; i < size; i++) {
        printf("Process %d with priority %d\n", queue[i].pid, queue[i].priority);
    }

    execute_processes(queue, &size);
}