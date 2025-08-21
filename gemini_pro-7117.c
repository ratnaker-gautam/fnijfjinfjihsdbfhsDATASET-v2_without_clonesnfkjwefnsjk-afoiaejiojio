//GEMINI-pro DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: funny
#include <stdio.h>
#include <stdlib.h>

// Process structure
typedef struct Process {
  int pid;    // Process ID
  int bt;    // Burst time
  int at;    // Arrival time
  int wt;    // Waiting time
  int tt;    // Turnaround time
} Process;

// Function to find the waiting time for all processes
void findWaitingTime(Process processes[], int n) {
  // Initialize the waiting time of all processes to 0
  for (int i = 0; i < n; i++) {
    processes[i].wt = 0;
  }

  // Calculate the waiting time for each process
  for (int i = 1; i < n; i++) {
    processes[i].wt = processes[i - 1].wt + processes[i - 1].bt;
  }
}

// Function to find the turnaround time for all processes
void findTurnAroundTime(Process processes[], int n) {
  // Calculate the turnaround time for each process
  for (int i = 0; i < n; i++) {
    processes[i].tt = processes[i].bt + processes[i].wt;
  }
}

// Function to find the average waiting time for all processes
float findAvgWaitingTime(Process processes[], int n) {
  // Calculate the total waiting time
  int total_wt = 0;
  for (int i = 0; i < n; i++) {
    total_wt += processes[i].wt;
  }

  // Return the average waiting time
  return (float)total_wt / n;
}

// Function to find the average turnaround time for all processes
float findAvgTurnAroundTime(Process processes[], int n) {
  // Calculate the total turnaround time
  int total_tt = 0;
  for (int i = 0; i < n; i++) {
    total_tt += processes[i].tt;
  }

  // Return the average turnaround time
  return (float)total_tt / n;
}

// Function to print the scheduling results
void printSchedulingResults(Process processes[], int n) {
  // Print the process details
  printf("\nProcess\t   Arrival Time\tBurst Time\tWaiting Time\tTurnaround Time\n");
  for (int i = 0; i < n; i++) {
    printf("%d\t\t%d\t\t%d\t\t%d\t\t%d\n", processes[i].pid, processes[i].at, processes[i].bt, processes[i].wt, processes[i].tt);
  }

  // Print the average waiting time and average turnaround time
  printf("\nAverage Waiting Time: %.2f\nAverage Turnaround Time: %.2f\n", findAvgWaitingTime(processes, n), findAvgTurnAroundTime(processes, n));
}

// Main function
int main() {
  // Initialize the processes
  Process processes[] = {
    {1, 5, 0},
    {2, 3, 2},
    {3, 6, 4},
    {4, 4, 6}
  };

  // Number of processes
  int n = sizeof(processes) / sizeof(processes[0]);

  // Sort the processes according to their arrival times
  for (int i = 0; i < n; i++) {
    for (int j = i + 1; j < n; j++) {
      if (processes[i].at > processes[j].at) {
        Process temp = processes[i];
        processes[i] = processes[j];
        processes[j] = temp;
      }
    }
  }

  // Calculate the waiting time and turnaround time for each process
  findWaitingTime(processes, n);
  findTurnAroundTime(processes, n);

  // Print the scheduling results
  printSchedulingResults(processes, n);

  return 0;
}