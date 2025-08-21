//Code Llama-13B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: Claude Shannon
// CPU Scheduling Algorithms Example Program
// Implementation of the FCFS (First-Come-First-Served) algorithm

#include <stdio.h>

#define MAX_PROCESSES 10

// Process structure
typedef struct {
  int pid;
  int arrival_time;
  int burst_time;
  int turnaround_time;
  int waiting_time;
} Process;

// Function to simulate the CPU scheduling algorithm
void simulate_cpu_scheduling(Process processes[], int n) {
  int i, current_process, total_waiting_time = 0, total_turnaround_time = 0;
  float average_waiting_time, average_turnaround_time;

  // Initialize the current process to 0
  current_process = 0;

  // Simulate the CPU scheduling algorithm
  while (current_process < n) {
    // Execute the current process
    printf("Executing process %d\n", processes[current_process].pid);

    // Update the waiting time and turnaround time for the current process
    processes[current_process].waiting_time += processes[current_process].burst_time;
    processes[current_process].turnaround_time += processes[current_process].burst_time;

    // Update the total waiting time and turnaround time
    total_waiting_time += processes[current_process].waiting_time;
    total_turnaround_time += processes[current_process].turnaround_time;

    // Increment the current process
    current_process++;
  }

  // Calculate the average waiting time and turnaround time
  average_waiting_time = (float)total_waiting_time / n;
  average_turnaround_time = (float)total_turnaround_time / n;

  // Print the results
  printf("Average waiting time: %f\n", average_waiting_time);
  printf("Average turnaround time: %f\n", average_turnaround_time);
}

// Driver code
int main() {
  // Initialize the processes
  Process processes[] = {{1, 0, 10, 0, 0}, {2, 2, 5, 0, 0}, {3, 4, 7, 0, 0}, {4, 6, 3, 0, 0}, {5, 8, 2, 0, 0}};
  int n = sizeof(processes) / sizeof(Process);

  // Simulate the CPU scheduling algorithm
  simulate_cpu_scheduling(processes, n);

  return 0;
}