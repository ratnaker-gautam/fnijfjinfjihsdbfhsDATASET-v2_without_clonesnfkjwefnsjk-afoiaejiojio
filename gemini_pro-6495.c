//GEMINI-pro DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: authentic
#include <stdio.h>
#include <stdlib.h>

// Structure to represent a process
typedef struct Process {
  int pid;          // Process ID
  int arrivalTime;  // Arrival time
  int burstTime;    // Burst time
  int priority;     // Priority
  int remainingTime;// Remaining burst time
} Process;

// Function to compare processes based on arrival time
int compareArrivalTime(const void *a, const void *b) {
  Process *p1 = (Process *)a;
  Process *p2 = (Process *)b;
  return p1->arrivalTime - p2->arrivalTime;
}

// Function to compare processes based on burst time
int compareBurstTime(const void *a, const void *b) {
  Process *p1 = (Process *)a;
  Process *p2 = (Process *)b;
  return p1->burstTime - p2->burstTime;
}

// Function to compare processes based on priority
int comparePriority(const void *a, const void *b) {
  Process *p1 = (Process *)a;
  Process *p2 = (Process *)b;
  return p1->priority - p2->priority;
}

// Function to find the waiting time for each process
void findWaitingTime(Process processes[], int n) {
  // Initialize waiting time of all processes to 0
  for (int i = 0; i < n; i++) {
    processes[i].remainingTime = processes[i].burstTime;
  }

  // Loop through all processes one by one
  for (int i = 0; i < n; i++) {
    // Get the current process
    Process currentProcess = processes[i];

    // Decrease the remaining time of all processes that have arrived before the current process
    for (int j = 0; j < n; j++) {
      if (processes[j].arrivalTime <= currentProcess.arrivalTime && processes[j].pid != currentProcess.pid) {
        processes[j].remainingTime -= currentProcess.burstTime;
      }
    }
  }
}

// Function to find the turnaround time for each process
void findTurnaroundTime(Process processes[], int n) {
  // Loop through all processes one by one
  for (int i = 0; i < n; i++) {
    // Get the current process
    Process currentProcess = processes[i];

    // Calculate the turnaround time for the current process
    processes[i].remainingTime += currentProcess.burstTime;
  }
}

// Function to print the scheduling algorithm results
void printSchedulingResults(Process processes[], int n) {
  // Calculate the average waiting time and average turnaround time
  float avgWaitingTime = 0;
  float avgTurnaroundTime = 0;
  for (int i = 0; i < n; i++) {
    avgWaitingTime += processes[i].remainingTime;
    avgTurnaroundTime += processes[i].remainingTime + processes[i].burstTime;
  }
  avgWaitingTime /= n;
  avgTurnaroundTime /= n;

  // Print the results
  printf("Scheduling algorithm results:\n");
  printf("---------------------------\n");
  printf("Process ID\tArrival Time\tBurst Time\tPriority\tWaiting Time\tTurnaround Time\n");
  for (int i = 0; i < n; i++) {
    printf("%d\t\t%d\t\t%d\t\t%d\t\t%d\t\t%d\n", processes[i].pid, processes[i].arrivalTime, processes[i].burstTime, processes[i].priority, processes[i].remainingTime, processes[i].remainingTime + processes[i].burstTime);
  }
  printf("---------------------------\n");
  printf("Average waiting time: %.2f\n", avgWaitingTime);
  printf("Average turnaround time: %.2f\n", avgTurnaroundTime);
}

// Main function
int main() {
  // Initialize the processes
  Process processes[] = {
    {1, 0, 5, 1},
    {2, 2, 3, 2},
    {3, 4, 4, 3},
    {4, 6, 2, 4},
    {5, 8, 1, 5}
  };

  // Get the number of processes
  int n = sizeof(processes) / sizeof(processes[0]);

  // Sort the processes based on arrival time
  qsort(processes, n, sizeof(Process), compareArrivalTime);

  // Find the waiting time for each process
  findWaitingTime(processes, n);

  // Find the turnaround time for each process
  findTurnaroundTime(processes, n);

  // Print the scheduling algorithm results
  printSchedulingResults(processes, n);

  return 0;
}