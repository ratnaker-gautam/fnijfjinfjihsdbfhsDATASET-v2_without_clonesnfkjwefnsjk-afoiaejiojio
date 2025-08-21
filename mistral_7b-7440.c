//MISTRAL-7B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <pthread.h>

#define MAX_PROC 10
#define Q_SIZE 10
#define MIN_PRIORITY 1
#define MAX_PRIORITY 10
#define TIME_SLICE 10

typedef struct {
    int pid;
    int priority;
    int arrived_time;
    int burst_time;
    int remaining_burst_time;
    int turn_around_time;
    int waiting_time;
} Process;

typedef struct {
    Process data[Q_SIZE];
    int front;
    int rear;
} Queue;

Queue ready_queue;
Queue completed_queue;

int process_count = 0;
int time_counter = 0;

void enqueue(Queue *q, Process p) {
    if ((q->rear + 1) % Q_SIZE == q->front) {
        printf("Queue is full\n");
        return;
    }

    q->data[q->rear] = p;
    q->rear = (q->rear + 1) % Q_SIZE;
}

Process dequeue(Queue *q) {
    if (q->front == q->rear) {
        printf("Queue is empty\n");
        Process empty;
        empty.pid = -1;
        return empty;
    }

    Process p = q->data[q->front];
    q->front = (q->front + 1) % Q_SIZE;
    return p;
}

void init_queues() {
    ready_queue.front = 0;
    ready_queue.rear = -1;
    completed_queue.front = 0;
    completed_queue.rear = -1;
}

void add_process(Process p) {
    enqueue(&ready_queue, p);
    process_count++;
}

void run_process(Process *p) {
    if (p->remaining_burst_time > 0) {
        p->remaining_burst_time -= TIME_SLICE;
        time_counter += TIME_SLICE;

        if (p->remaining_burst_time == 0) {
            p->turn_around_time = time_counter;
            p->waiting_time = p->turn_around_time - p->arrived_time;

            if (p->priority <= MAX_PRIORITY) {
                enqueue(&completed_queue, *p);
            }
        }
    } else {
        if (p->priority <= MAX_PRIORITY) {
            Process next = dequeue(&ready_queue);
            run_process(&next);
        }
    }
}

void print_completed_processes() {
    Process p;

    while ((p = dequeue(&completed_queue)).pid != -1) {
        printf("Process %d: Turnaround Time = %d, Waiting Time = %d\n", p.pid, p.turn_around_time, p.waiting_time);
    }
}

int main() {
    init_queues();

    Process processes[MAX_PROC];

    for (int i = 0; i < MAX_PROC; i++) {
        processes[i].pid = i + 1;
        processes[i].priority = rand() % (MAX_PRIORITY - MIN_PRIORITY + 1) + MIN_PRIORITY;
        processes[i].arrived_time = rand() % 100;
        processes[i].burst_time = rand() % 50 + 1;
        processes[i].remaining_burst_time = processes[i].burst_time;

        add_process(processes[i]);
    }

    while (process_count > 0) {
        Process p = dequeue(&ready_queue);
        run_process(&p);
    }

    print_completed_processes();

    return 0;
}