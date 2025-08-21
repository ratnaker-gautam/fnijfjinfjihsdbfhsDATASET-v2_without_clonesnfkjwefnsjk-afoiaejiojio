//GEMINI-pro DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Process structure
typedef struct Process {
    int pid;        // Process ID
    int arrival_time; // Arrival time
    int burst_time;   // Burst time
    int priority;    // Priority
    int remaining_time; // Remaining time
    struct Process *next; // Next process in the queue
} Process;

// Queue structure
typedef struct Queue {
    Process *front; // Front of the queue
    Process *rear;  // Rear of the queue
} Queue;

// Function to create a new process
Process *create_process(int pid, int arrival_time, int burst_time, int priority) {
    Process *new_process = (Process *)malloc(sizeof(Process));
    new_process->pid = pid;
    new_process->arrival_time = arrival_time;
    new_process->burst_time = burst_time;
    new_process->priority = priority;
    new_process->remaining_time = burst_time;
    new_process->next = NULL;
    return new_process;
}

// Function to add a process to the queue
void enqueue(Queue *queue, Process *process) {
    if (queue->rear == NULL) {
        queue->front = queue->rear = process;
    } else {
        queue->rear->next = process;
        queue->rear = process;
    }
}

// Function to remove a process from the queue
Process *dequeue(Queue *queue) {
    if (queue->front == NULL) {
        return NULL;
    } else {
        Process *temp = queue->front;
        queue->front = queue->front->next;
        if (queue->front == NULL) {
            queue->rear = NULL;
        }
        return temp;
    }
}

// Function to compare two processes based on their arrival time
int compare_arrival_time(const void *a, const void *b) {
    Process *process1 = (Process *)a;
    Process *process2 = (Process *)b;
    return process1->arrival_time - process2->arrival_time;
}

// Function to compare two processes based on their priority
int compare_priority(const void *a, const void *b) {
    Process *process1 = (Process *)a;
    Process *process2 = (Process *)b;
    return process1->priority - process2->priority;
}

// Function to simulate FCFS scheduling
void FCFS(Process *processes, int num_processes) {
    // Sort the processes by arrival time
    qsort(processes, num_processes, sizeof(Process), compare_arrival_time);

    // Create a queue to store the processes
    Queue queue;
    queue.front = queue.rear = NULL;

    // Add the processes to the queue
    for (int i = 0; i < num_processes; i++) {
        enqueue(&queue, &processes[i]);
    }

    // Simulate the scheduling
    int current_time = 0;
    while (queue.front != NULL) {
        // Get the next process from the queue
        Process *process = dequeue(&queue);

        // Print the process information
        printf("PID: %d, Arrival Time: %d, Burst Time: %d, Priority: %d\n",
               process->pid, process->arrival_time, process->burst_time, process->priority);

        // Update the current time
        current_time += process->burst_time;
    }
}

// Function to simulate SJF scheduling
void SJF(Process *processes, int num_processes) {
    // Sort the processes by arrival time
    qsort(processes, num_processes, sizeof(Process), compare_arrival_time);

    // Create a queue to store the processes
    Queue queue;
    queue.front = queue.rear = NULL;

    // Add the processes to the queue
    for (int i = 0; i < num_processes; i++) {
        enqueue(&queue, &processes[i]);
    }

    // Simulate the scheduling
    int current_time = 0;
    while (queue.front != NULL) {
        // Get the next process from the queue with the shortest remaining time
        Process *process = queue.front;
        for (Process *temp = queue.front->next; temp != NULL; temp = temp->next) {
            if (temp->remaining_time < process->remaining_time) {
                process = temp;
            }
        }

        // Print the process information
        printf("PID: %d, Arrival Time: %d, Burst Time: %d, Priority: %d\n",
               process->pid, process->arrival_time, process->burst_time, process->priority);

        // Update the current time and the remaining time of the process
        current_time += process->remaining_time;
        process->remaining_time = 0;

        // Remove the process from the queue
        dequeue(&queue);
    }
}

// Function to simulate priority scheduling
void priority(Process *processes, int num_processes) {
    // Sort the processes by arrival time
    qsort(processes, num_processes, sizeof(Process), compare_arrival_time);

    // Create a queue to store the processes
    Queue queue;
    queue.front = queue.rear = NULL;

    // Add the processes to the queue
    for (int i = 0; i < num_processes; i++) {
        enqueue(&queue, &processes[i]);
    }

    // Simulate the scheduling
    int current_time = 0;
    while (queue.front != NULL) {
        // Get the next process from the queue with the highest priority
        Process *process = queue.front;
        for (Process *temp = queue.front->next; temp != NULL; temp = temp->next) {
            if (temp->priority > process->priority) {
                process = temp;
            }
        }

        // Print the process information
        printf("PID: %d, Arrival Time: %d, Burst Time: %d, Priority: %d\n",
               process->pid, process->arrival_time, process->burst_time, process->priority);

        // Update the current time and the remaining time of the process
        current_time += process->remaining_time;
        process->remaining_time = 0;

        // Remove the process from the queue
        dequeue(&queue);
    }
}

// Main function
int main() {
    // Create the processes
    Process processes[] = {
        {1, 0, 5, 1},
        {2, 1, 3, 2},
        {3, 2, 4, 3},
        {4, 4, 1, 4},
        {5, 5, 2, 5},
    };
    int num_processes = sizeof(processes) / sizeof(processes[0]);

    // Simulate FCFS scheduling
    printf("FCFS:\n");
    FCFS(processes, num_processes);

    // Simulate SJF scheduling
    printf("\nSJF:\n");
    SJF(processes, num_processes);

    // Simulate priority scheduling
    printf("\nPriority:\n");
    priority(processes, num_processes);

    return 0;
}