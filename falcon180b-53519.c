//Falcon-180B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100
#define TIME_QUANTUM 2

struct process {
    int id;
    int burst_time;
    int waiting_time;
    int turnaround_time;
};

void add_process(struct process *queue, int size, int *rear, int id, int burst_time) {
    if ((*rear) == MAX - 1)
        printf("\nQueue is Full!!");
    else {
        (*rear)++;
        queue[*rear].id = id;
        queue[*rear].burst_time = burst_time;
        queue[*rear].waiting_time = queue[*rear].turnaround_time = 0;
    }
}

void execute_processes(struct process *queue, int size, int *front, int *rear, int quantum) {
    while ((*front) <= (*rear)) {
        if (queue[*front].burst_time > quantum) {
            queue[*front].burst_time -= quantum;
            for (int i = (*front) + 1; i <= (*rear); i++)
                queue[i].waiting_time += quantum;
            add_process(queue, size, rear, queue[*front].id, queue[*front].burst_time);
            (*front)++;
        } else {
            for (int i = (*front) + 1; i <= (*rear); i++)
                queue[i].waiting_time += queue[*front].burst_time;
            queue[*front].turnaround_time = queue[*front].waiting_time + queue[*front].burst_time;
            (*front)++;
        }
    }
}

void print_queue(struct process *queue, int front, int rear) {
    printf("\nProcess ID\tBurst Time\tWaiting Time\tTurnaround Time\n");
    for (int i = front; i <= rear; i++) {
        printf("%d\t\t%d\t\t%d\t\t%d\n", queue[i].id, queue[i].burst_time, queue[i].waiting_time, queue[i].turnaround_time);
    }
}

int main() {
    struct process queue[MAX];
    int front = 0, rear = -1;
    int quantum = TIME_QUANTUM;

    add_process(queue, MAX, &rear, 1, 5);
    add_process(queue, MAX, &rear, 2, 3);
    add_process(queue, MAX, &rear, 3, 8);

    execute_processes(queue, MAX, &front, &rear, quantum);

    print_queue(queue, front, rear);

    return 0;
}