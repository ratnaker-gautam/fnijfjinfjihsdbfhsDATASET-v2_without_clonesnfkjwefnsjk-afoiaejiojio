//Code Llama-13B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: calm
/*
 * CPU Scheduling Algorithm: First-Come-First-Served (FCFS)
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_PROCESSES 10

// Process structure
typedef struct {
  int pid;
  int arrival_time;
  int burst_time;
  int turnaround_time;
  int waiting_time;
  int completion_time;
} Process;

// Function to print process schedule
void print_schedule(Process *processes, int n) {
  for (int i = 0; i < n; i++) {
    printf("Process %d: Arrival time = %d, Burst time = %d, Turnaround time = %d, Waiting time = %d, Completion time = %d\n", processes[i].pid, processes[i].arrival_time, processes[i].burst_time, processes[i].turnaround_time, processes[i].waiting_time, processes[i].completion_time);
  }
}

// Function to calculate turnaround time and waiting time
void calculate_turnaround_waiting_time(Process *processes, int n) {
  for (int i = 0; i < n; i++) {
    processes[i].turnaround_time = processes[i].completion_time - processes[i].arrival_time;
    processes[i].waiting_time = processes[i].turnaround_time - processes[i].burst_time;
  }
}

// Function to sort processes by arrival time
void sort_processes(Process *processes, int n) {
  for (int i = 0; i < n - 1; i++) {
    for (int j = i + 1; j < n; j++) {
      if (processes[i].arrival_time > processes[j].arrival_time) {
        Process temp = processes[i];
        processes[i] = processes[j];
        processes[j] = temp;
      }
    }
  }
}

// Function to run FCFS algorithm
void run_fcfs(Process *processes, int n) {
  // Sort processes by arrival time
  sort_processes(processes, n);

  // Calculate burst time and completion time
  int burst_time = 0;
  int completion_time = 0;
  for (int i = 0; i < n; i++) {
    processes[i].burst_time = rand() % 10 + 1;
    processes[i].completion_time = processes[i].arrival_time + processes[i].burst_time;
    burst_time += processes[i].burst_time;
    completion_time += processes[i].completion_time;
  }

  // Calculate turnaround time and waiting time
  calculate_turnaround_waiting_time(processes, n);

  // Print schedule
  print_schedule(processes, n);
}

// Main function
int main() {
  // Initialize processes
  Process processes[MAX_PROCESSES] = {
    {1, 0, 0, 0, 0, 0},
    {2, 2, 0, 0, 0, 0},
    {3, 5, 0, 0, 0, 0},
    {4, 7, 0, 0, 0, 0},
    {5, 9, 0, 0, 0, 0}
  };

  // Run FCFS algorithm
  run_fcfs(processes, MAX_PROCESSES);

  return 0;
}