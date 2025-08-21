//GEMINI-pro DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: Cyberpunk
// Neon Genesis Protocol Kernel v0.22
// Copyright (c) 2142 Tyrell Corporation

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// CPU Scheduling Algorithms
enum algos { FCFS, SJF, PRIO, RR, MLFQ };

// Process structure
typedef struct process {
    int pid;        // Process ID
    int arrival;    // Arrival time
    int burst;      // Burst time
    int priority;   // Priority
    int remaining;  // Remaining burst time
} process;

// Queue structure
typedef struct queue {
    int front;
    int rear;
    int size;
    process* data;
} queue;

// Create a new queue
queue* create_queue(int size) {
    queue* q = (queue*)malloc(sizeof(queue));
    q->front = -1;
    q->rear = -1;
    q->size = size;
    q->data = (process*)malloc(size * sizeof(process));
    return q;
}

// Check if the queue is empty
int is_empty(queue* q) {
    return q->front == -1;
}

// Check if the queue is full
int is_full(queue* q) {
    return q->rear == q->size - 1;
}

// Enqueue a process into the queue
void enqueue(queue* q, process p) {
    if (is_full(q)) {
        printf("Queue is full!\n");
        return;
    }
    q->data[++q->rear] = p;
    if (q->front == -1) {
        q->front = 0;
    }
}

// Dequeue a process from the queue
process dequeue(queue* q) {
    if (is_empty(q)) {
        printf("Queue is empty!\n");
        return (process){-1, -1, -1, -1, -1};
    }
    process p = q->data[q->front++];
    if (q->front > q->rear) {
        q->front = q->rear = -1;
    }
    return p;
}

// Sort the processes in the queue
void sort_queue(queue* q) {
    for (int i = 0; i < q->size; i++) {
        for (int j = i + 1; j < q->size; j++) {
            if (q->data[i].burst > q->data[j].burst) {
                process temp = q->data[i];
                q->data[i] = q->data[j];
                q->data[j] = temp;
            }
        }
    }
}

// FCFS (First-Come First-Served)
void fcfs(queue* q) {
    printf("FCFS Scheduling:\n");
    int total_time = 0;
    while (!is_empty(q)) {
        process p = dequeue(q);
        total_time += p.burst;
        printf("Process %d: %d\n", p.pid, total_time);
    }
}

// SJF (Shortest Job First)
void sjf(queue* q) {
    printf("SJF Scheduling:\n");
    int total_time = 0;
    while (!is_empty(q)) {
        sort_queue(q);
        process p = dequeue(q);
        total_time += p.burst;
        printf("Process %d: %d\n", p.pid, total_time);
    }
}

// PRIO (Priority)
void prio(queue* q) {
    printf("Priority Scheduling:\n");
    int total_time = 0;
    while (!is_empty(q)) {
        sort_queue(q);
        process p = dequeue(q);
        total_time += p.burst;
        printf("Process %d: %d\n", p.pid, total_time);
    }
}

// RR (Round Robin)
void rr(queue* q, int quantum) {
    printf("Round Robin Scheduling (Quantum: %d):\n", quantum);
    int total_time = 0;
    while (!is_empty(q)) {
        for (int i = 0; i < q->size; i++) {
            process p = q->data[i];
            if (p.burst > 0) {
                if (p.burst > quantum) {
                    p.burst -= quantum;
                    total_time += quantum;
                    printf("Process %d: %d\n", p.pid, total_time);
                    enqueue(q, p);
                } else {
                    total_time += p.burst;
                    printf("Process %d: %d\n", p.pid, total_time);
                    p.burst = 0;
                }
            }
        }
    }
}

// MLFQ (Multi-Level Feedback Queue)
void mlfq(queue* q) {
    printf("MLFQ Scheduling:\n");
    int total_time = 0;
    queue* queues[3];
    for (int i = 0; i < 3; i++) {
        queues[i] = create_queue(q->size);
    }
    while (!is_empty(q)) {
        process p = dequeue(q);
        enqueue(queues[p.priority], p);
    }
    for (int i = 0; i < 3; i++) {
        while (!is_empty(queues[i])) {
            process p = dequeue(queues[i]);
            total_time += p.burst;
            printf("Process %d: %d\n", p.pid, total_time);
        }
    }
}

// Main function
int main() {
    int n, algo;
    printf("Enter the number of processes: ");
    scanf("%d", &n);
    queue* q = create_queue(n);
    printf("Enter the arrival and burst times of the processes:\n");
    for (int i = 0; i < n; i++) {
        process p;
        printf("Process %d: ", i + 1);
        scanf("%d %d", &p.arrival, &p.burst);
        p.pid = i + 1;
        p.priority = 0;
        p.remaining = p.burst;
        enqueue(q, p);
    }
    printf("Enter the scheduling algorithm (0: FCFS, 1: SJF, 2: PRIO, 3: RR, 4: MLFQ): ");
    scanf("%d", &algo);
    switch (algo) {
        case FCFS:
            fcfs(q);
            break;
        case SJF:
            sjf(q);
            break;
        case PRIO:
            prio(q);
            break;
        case RR:
            int quantum;
            printf("Enter the quantum: ");
            scanf("%d", &quantum);
            rr(q, quantum);
            break;
        case MLFQ:
            mlfq(q);
            break;
        default:
            printf("Invalid algorithm!\n");
            break;
    }
    return 0;
}