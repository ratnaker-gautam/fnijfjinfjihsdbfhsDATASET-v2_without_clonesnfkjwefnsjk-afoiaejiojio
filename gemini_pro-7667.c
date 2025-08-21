//GEMINI-pro DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>

// Structure to represent a process
typedef struct Process {
    int pid;        // Process ID
    int arrival;    // Arrival time
    int burst;      // Burst time
    int priority;   // Priority
    int left;       // Remaining burst time
} Process;

// Function to compare two processes based on their arrival times
int compareArrival(const void *a, const void *b) {
    Process *p1 = (Process *)a;
    Process *p2 = (Process *)b;
    return p1->arrival - p2->arrival;
}

// Function to compare two processes based on their priorities
int comparePriority(const void *a, const void *b) {
    Process *p1 = (Process *)a;
    Process *p2 = (Process *)b;
    return p1->priority - p2->priority;
}

// Function to implement FCFS scheduling algorithm
void fcfs(Process processes[], int n) {
    // Sort processes based on arrival times
    qsort(processes, n, sizeof(Process), compareArrival);

    // Initialize variables to keep track of total waiting time and turnaround time
    int totalWaitingTime = 0;
    int totalTurnaroundTime = 0;

    // Iterate over all processes
    for (int i = 0; i < n; i++) {
        // Calculate waiting time for the current process
        int waitingTime = processes[i].arrival;

        // Calculate turnaround time for the current process
        int turnaroundTime = waitingTime + processes[i].burst;

        // Update total waiting time and turnaround time
        totalWaitingTime += waitingTime;
        totalTurnaroundTime += turnaroundTime;

        // Print process details
        printf("Process %d: Waiting time = %d, Turnaround time = %d\n", processes[i].pid, waitingTime, turnaroundTime);
    }

    // Calculate average waiting time and average turnaround time
    float avgWaitingTime = (float)totalWaitingTime / n;
    float avgTurnaroundTime = (float)totalTurnaroundTime / n;

    // Print average waiting time and average turnaround time
    printf("Average waiting time: %.2f\n", avgWaitingTime);
    printf("Average turnaround time: %.2f\n", avgTurnaroundTime);
}

// Function to implement SJF scheduling algorithm
void sjf(Process processes[], int n) {
    // Sort processes based on arrival times
    qsort(processes, n, sizeof(Process), compareArrival);

    // Initialize variables to keep track of total waiting time and turnaround time
    int totalWaitingTime = 0;
    int totalTurnaroundTime = 0;

    // Initialize a queue to store processes that are ready to run
    int queue[n];
    int front = 0;
    int rear = 0;

    // Simulation loop
    int time = 0;
    while (front <= rear || time < processes[n - 1].arrival) {
        // Check if any processes arrive at the current time
        for (int i = 0; i < n; i++) {
            if (processes[i].arrival == time) {
                queue[rear] = i;
                rear++;
            }
        }

        // If the CPU is idle and there are processes in the queue, schedule the process with the shortest burst time
        if (front <= rear) {
            int shortestProcess = front;
            for (int i = front + 1; i < rear; i++) {
                if (processes[queue[i]].burst < processes[queue[shortestProcess]].burst) {
                    shortestProcess = i;
                }
            }

            // Execute the scheduled process
            int process = queue[shortestProcess];
            processes[process].left -= 1;

            // If the process is completed, calculate waiting time and turnaround time
            if (processes[process].left == 0) {
                int waitingTime = time - processes[process].arrival;
                int turnaroundTime = waitingTime + processes[process].burst;

                // Update total waiting time and turnaround time
                totalWaitingTime += waitingTime;
                totalTurnaroundTime += turnaroundTime;

                // Print process details
                printf("Process %d: Waiting time = %d, Turnaround time = %d\n", processes[process].pid, waitingTime, turnaroundTime);

                // Remove the completed process from the queue
                for (int i = shortestProcess; i < rear - 1; i++) {
                    queue[i] = queue[i + 1];
                }
                rear--;
            }
        }

        // Increment time
        time++;
    }

    // Calculate average waiting time and average turnaround time
    float avgWaitingTime = (float)totalWaitingTime / n;
    float avgTurnaroundTime = (float)totalTurnaroundTime / n;

    // Print average waiting time and average turnaround time
    printf("Average waiting time: %.2f\n", avgWaitingTime);
    printf("Average turnaround time: %.2f\n", avgTurnaroundTime);
}

// Function to implement priority scheduling algorithm
void priority(Process processes[], int n) {
    // Sort processes based on arrival times
    qsort(processes, n, sizeof(Process), compareArrival);

    // Initialize variables to keep track of total waiting time and turnaround time
    int totalWaitingTime = 0;
    int totalTurnaroundTime = 0;

    // Initialize a queue to store processes that are ready to run
    int queue[n];
    int front = 0;
    int rear = 0;

    // Simulation loop
    int time = 0;
    while (front <= rear || time < processes[n - 1].arrival) {
        // Check if any processes arrive at the current time
        for (int i = 0; i < n; i++) {
            if (processes[i].arrival == time) {
                queue[rear] = i;
                rear++;
            }
        }

        // If the CPU is idle and there are processes in the queue, schedule the process with the highest priority
        if (front <= rear) {
            int highestPriority = front;
            for (int i = front + 1; i < rear; i++) {
                if (processes[queue[i]].priority > processes[queue[highestPriority]].priority) {
                    highestPriority = i;
                }
            }

            // Execute the scheduled process
            int process = queue[highestPriority];
            processes[process].left -= 1;

            // If the process is completed, calculate waiting time and turnaround time
            if (processes[process].left == 0) {
                int waitingTime = time - processes[process].arrival;
                int turnaroundTime = waitingTime + processes[process].burst;

                // Update total waiting time and turnaround time
                totalWaitingTime += waitingTime;
                totalTurnaroundTime += turnaroundTime;

                // Print process details
                printf("Process %d: Waiting time = %d, Turnaround time = %d\n", processes[process].pid, waitingTime, turnaroundTime);

                // Remove the completed process from the queue
                for (int i = highestPriority; i < rear - 1; i++) {
                    queue[i] = queue[i + 1];
                }
                rear--;
            }
        }

        // Increment time
        time++;
    }

    // Calculate average waiting time and average turnaround time
    float avgWaitingTime = (float)totalWaitingTime / n;
    float avgTurnaroundTime = (float)totalTurnaroundTime / n;

    // Print average waiting time and average turnaround time
    printf("Average waiting time: %.2f\n", avgWaitingTime);
    printf("Average turnaround time: %.2f\n", avgTurnaroundTime);
}

// Main function
int main() {
    // Create an array of processes
    Process processes[] = {
        {1, 0, 5, 3},
        {2, 1, 4, 2},
        {3, 2, 3, 1},
        {4, 4, 2, 4},
        {5, 5, 1, 5}
    };

    // Get the number of processes
    int n = sizeof(processes) / sizeof(Process);

    // Run FCFS scheduling algorithm
    printf("FCFS scheduling:\n");
    fcfs(processes, n);

    // Run SJF scheduling algorithm
    printf("\nSJF scheduling:\n");
    sjf(processes, n);

    // Run priority scheduling algorithm
    printf("\nPriority scheduling:\n");
    priority(processes, n);

    return 0;
}