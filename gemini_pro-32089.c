//GEMINI-pro DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: detailed
#include <stdio.h>
#include <stdlib.h>

// Process structure
typedef struct Process {
    int pid;         // Process ID
    int arrivalTime; // Arrival time
    int burstTime;   // Burst time
    int waitingTime; // Waiting time
    int turnaroundTime; // Turnaround time
} Process;

// Function to sort the processes according to their arrival times
void sortProcesses(Process *processes, int numProcesses) {
    for (int i = 0; i < numProcesses; i++) {
        for (int j = i + 1; j < numProcesses; j++) {
            if (processes[i].arrivalTime > processes[j].arrivalTime) {
                Process temp = processes[i];
                processes[i] = processes[j];
                processes[j] = temp;
            }
        }
    }
}

// Function to calculate the waiting time and turnaround time of the processes
void calculateWaitingAndTurnaroundTime(Process *processes, int numProcesses) {
    // Initialize the waiting time and turnaround time of all processes to 0
    for (int i = 0; i < numProcesses; i++) {
        processes[i].waitingTime = 0;
        processes[i].turnaroundTime = 0;
    }

    // Calculate the waiting time of each process
    for (int i = 1; i < numProcesses; i++) {
        processes[i].waitingTime = processes[i - 1].waitingTime + processes[i - 1].burstTime;
    }

    // Calculate the turnaround time of each process
    for (int i = 0; i < numProcesses; i++) {
        processes[i].turnaroundTime = processes[i].waitingTime + processes[i].burstTime;
    }
}

// Function to print the Gantt chart of the processes
void printGanttChart(Process *processes, int numProcesses) {
    // Print the header of the Gantt chart
    printf("Gantt Chart:\n");
    printf("-----------------------------------------------------------------\n");
    printf("| Process | Arrival Time | Burst Time | Waiting Time | Turnaround Time |\n");
    printf("-----------------------------------------------------------------\n");

    // Print the body of the Gantt chart
    for (int i = 0; i < numProcesses; i++) {
        printf("| P%d      | %d          | %d         | %d           | %d            |\n", processes[i].pid, processes[i].arrivalTime, processes[i].burstTime, processes[i].waitingTime, processes[i].turnaroundTime);
    }

    // Print the footer of the Gantt chart
    printf("-----------------------------------------------------------------\n");
}

// Function to calculate the average waiting time and turnaround time of the processes
void calculateAverageWaitingAndTurnaroundTime(Process *processes, int numProcesses) {
    // Calculate the total waiting time and turnaround time of the processes
    int totalWaitingTime = 0;
    int totalTurnaroundTime = 0;
    for (int i = 0; i < numProcesses; i++) {
        totalWaitingTime += processes[i].waitingTime;
        totalTurnaroundTime += processes[i].turnaroundTime;
    }

    // Calculate the average waiting time and turnaround time of the processes
    float avgWaitingTime = (float)totalWaitingTime / numProcesses;
    float avgTurnaroundTime = (float)totalTurnaroundTime / numProcesses;

    // Print the average waiting time and turnaround time of the processes
    printf("Average Waiting Time: %.2f\n", avgWaitingTime);
    printf("Average Turnaround Time: %.2f\n", avgTurnaroundTime);
}

// Main function
int main() {
    // Initialize the processes
    Process processes[] = {
        {1, 0, 4},
        {2, 2, 2},
        {3, 4, 1},
        {4, 6, 3},
        {5, 8, 2},
    };

    // Sort the processes according to their arrival times
    sortProcesses(processes, 5);

    // Calculate the waiting time and turnaround time of the processes
    calculateWaitingAndTurnaroundTime(processes, 5);

    // Print the Gantt chart of the processes
    printGanttChart(processes, 5);

    // Calculate the average waiting time and turnaround time of the processes
    calculateAverageWaitingAndTurnaroundTime(processes, 5);

    return 0;
}