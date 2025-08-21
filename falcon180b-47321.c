//Falcon-180B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PROCESSES 10
#define MAX_CPU_TIME_QUANTUM 100

typedef struct process {
    int pid;
    int burst_time;
    int waiting_time;
    int turnaround_time;
} Process;

void add_process(Process *queue, int size, int *rear, int pid, int burst_time) {
    if ((*rear) == MAX_PROCESSES - 1)
        printf("\nQueue is Full!!");
    else {
        (*rear)++;
        queue[*rear].pid = pid;
        queue[*rear].burst_time = burst_time;
        queue[*rear].waiting_time = queue[*rear].turnaround_time = 0;
    }
}

void execute_processes(Process *queue, int size, int *front, int *rear, int quantum) {
    while ((*front) <= (*rear)) {
        if (queue[*front].burst_time > quantum) {
            queue[*front].burst_time -= quantum;
            for (int i = (*front) + 1; i <= (*rear); i++)
                queue[i].waiting_time += quantum;
            add_process(queue, size, rear, queue[*front].pid, queue[*front].burst_time);
            (*front)++;
        } else {
            for (int i = (*front) + 1; i <= (*rear); i++)
                queue[i].waiting_time += queue[*front].burst_time;
            queue[*front].turnaround_time = queue[*front].waiting_time + queue[*front].burst_time;
            (*front)++;
        }
    }
}

void print_queue(Process *queue, int front, int rear) {
    printf("\nProcess ID\tBurst Time\tWaiting Time\tTurnaround Time\n");
    for (int i = front; i <= rear; i++) {
        printf("%d\t\t%d\t\t%d\t\t%d\n", queue[i].pid, queue[i].burst_time, queue[i].waiting_time, queue[i].turnaround_time);
    }
}

int main() {
    Process queue[MAX_PROCESSES];
    int front = 0, rear = -1;
    int quantum = MAX_CPU_TIME_QUANTUM;

    add_process(queue, MAX_PROCESSES, &rear, 1, 5);
    add_process(queue, MAX_PROCESSES, &rear, 2, 3);
    add_process(queue, MAX_PROCESSES, &rear, 3, 8);

    execute_processes(queue, MAX_PROCESSES, &front, &rear, quantum);

    print_queue(queue, front, rear);

    return 0;
}