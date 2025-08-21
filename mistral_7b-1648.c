//MISTRAL-7B DATASET v1.0 Category: Task Scheduler ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_TASKS 100

typedef struct {
    int id;
    float priority;
} Task;

typedef struct {
    Task tasks[MAX_TASKS];
    int count;
} Queue;

void push(Queue *q, int id, float priority) {
    if (q->count >= MAX_TASKS) {
        fprintf(stderr, "Queue is full\n");
        return;
    }

    q->tasks[q->count++] = (Task){id, priority};
}

Task pop(Queue *q) {
    if (q->count == 0) {
        fprintf(stderr, "Queue is empty\n");
        Task empty = {-1, 0.0};
        return empty;
    }

    int i = q->count - 1;
    Task task = q->tasks[i];
    q->count--;

    return task;
}

float binary_entropy(float p) {
    if (p <= 0 || p >= 1) {
        fprintf(stderr, "Invalid probability %f\n", p);
        exit(1);
    }

    return -p * log2(p) - (1 - p) * log2(1 - p);
}

int main() {
    Queue q = {0};

    push(&q, 1, 3.0 / log2(3.0)); // Task 1: 30% probability
    push(&q, 2, 2.0 / log2(4.0)); // Task 2: 50% probability
    push(&q, 3, 1.0 / log2(2.0)); // Task 3: 100% probability

    while (q.count > 0) {
        Task current = pop(&q);
        printf("Executing task %d with priority %.3f\n", current.id, current.priority);

        // Simulate execution time
        sleep(1);
    }

    return 0;
}