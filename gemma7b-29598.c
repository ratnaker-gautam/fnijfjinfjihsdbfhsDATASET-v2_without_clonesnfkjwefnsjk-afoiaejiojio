//Gemma-7B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>

#define MAX_PROCESS 5
#define MAX_QUEUE_SIZE 10

typedef struct Process
{
    int process_id;
    char name[20];
    int burst_time;
    int remaining_time;
    struct Queue *queue;
} Process;

typedef struct Queue
{
    Process **processes;
    int size;
    int front;
    int rear;
} Queue;

void initialize_queue(Queue *queue)
{
    queue->processes = NULL;
    queue->size = 0;
    queue->front = -1;
    queue->rear = -1;
}

void enqueue(Queue *queue, Process *process)
{
    if (queue->size == queue->size)
    {
        return;
    }

    process->queue = queue;

    if (queue->front == -1)
    {
        queue->front = 0;
    }

    queue->processes[queue->rear] = process;
    queue->rear++;
    queue->size++;
}

Process *dequeue(Queue *queue)
{
    if (queue->size == 0)
    {
        return NULL;
    }

    Process *process = queue->processes[queue->front];
    queue->processes[queue->front] = NULL;
    queue->front++;
    queue->size--;

    return process;
}

void simulate_cpu(Process *process)
{
    process->remaining_time--;

    if (process->remaining_time == 0)
    {
        printf("Process %d completed.\n", process->process_id);
    }
}

int main()
{
    Process processes[MAX_PROCESS];

    for (int i = 0; i < MAX_PROCESS; i++)
    {
        processes[i].process_id = i + 1;
        processes[i].name[0] = 'A' + i;
        processes[i].burst_time = rand() % 10;
        processes[i].remaining_time = processes[i].burst_time;
    }

    Queue queue;
    initialize_queue(&queue);

    for (int i = 0; i < MAX_PROCESS; i++)
    {
        enqueue(&queue, &processes[i]);
    }

    while (!queue.size)
    {
        simulate_cpu(&processes[0]);
    }

    return 0;
}