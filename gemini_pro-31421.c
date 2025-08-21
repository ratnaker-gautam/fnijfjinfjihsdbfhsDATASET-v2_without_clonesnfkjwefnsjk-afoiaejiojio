//GEMINI-pro DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: Donald Knuth
// Pre-emptive Priority Scheduling with Aging
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PROCESSES 10
#define QUANTUM 10

typedef struct {
  int pid;
  int arrival_time;
  int burst_time;
  int priority;
  int remaining_time;
  int waiting_time;
  int turnaround_time;
} Process;

// Comparator for comparing processes by priority
int compare_priority(const void *a, const void *b) {
  Process *p1 = (Process *)a;
  Process *p2 = (Process *)b;
  return p2->priority - p1->priority;
}

// Comparator for comparing processes by arrival time
int compare_arrival_time(const void *a, const void *b) {
  Process *p1 = (Process *)a;
  Process *p2 = (Process *)b;
  return p1->arrival_time - p2->arrival_time;
}

// Comparator for comparing processes by remaining time
int compare_remaining_time(const void *a, const void *b) {
  Process *p1 = (Process *)a;
  Process *p2 = (Process *)b;
  return p1->remaining_time - p2->remaining_time;
}

// Calculate waiting time and turnaround time
void calculate_waiting_and_turnaround_time(Process *processes, int n) {
  for (int i = 0; i < n; i++) {
    processes[i].waiting_time = processes[i].turnaround_time - processes[i].burst_time;
  }
}

// Pre-emptive Priority Scheduling with Aging
void preemptive_priority_scheduling_with_aging(Process *processes, int n) {
  int current_time = 0;
  int completed_processes = 0;
  int running_process = -1;
  int aging_factor = 2;

  while (completed_processes < n) {
    // Sort processes by arrival time
    qsort(processes, n, sizeof(Process), compare_arrival_time);

    // Find the first process that has arrived and has not been completed
    int next_process = -1;
    for (int i = 0; i < n; i++) {
      if (processes[i].arrival_time <= current_time && processes[i].remaining_time > 0) {
        next_process = i;
        break;
      }
    }

    // If no process is ready, increment the current time and continue
    if (next_process == -1) {
      current_time++;
      continue;
    }

    // Sort processes by priority (highest priority first)
    qsort(processes, n, sizeof(Process), compare_priority);

    // If the running process has changed, increment its waiting time and update its priority
    if (running_process != next_process) {
      if (running_process != -1) {
        processes[running_process].waiting_time++;
        processes[running_process].priority += aging_factor;
      }
      running_process = next_process;
    }

    // Execute the running process for one quantum
    processes[running_process].remaining_time--;
    current_time++;

    // If the running process has completed, mark it as completed and increment the completed process count
    if (processes[running_process].remaining_time == 0) {
      processes[running_process].turnaround_time = current_time;
      completed_processes++;
      running_process = -1;
    }
  }

  // Calculate waiting time and turnaround time for all processes
  calculate_waiting_and_turnaround_time(processes, n);
}

// Print the results
void print_results(Process *processes, int n) {
  printf("Process ID\tArrival Time\tBurst Time\tPriority\tWaiting Time\tTurnaround Time\n");
  for (int i = 0; i < n; i++) {
    printf("%d\t\t%d\t\t%d\t\t%d\t\t%d\t\t%d\n", processes[i].pid, processes[i].arrival_time, processes[i].burst_time, processes[i].priority, processes[i].waiting_time, processes[i].turnaround_time);
  }
}

int main() {
  // Initialize the processes
  Process processes[] = {
    {1, 0, 10, 3},
    {2, 1, 5, 1},
    {3, 2, 8, 4},
    {4, 4, 6, 2},
    {5, 5, 4, 5},
  };
  int n = sizeof(processes) / sizeof(processes[0]);

  // Sort processes by arrival time
  qsort(processes, n, sizeof(Process), compare_arrival_time);

  // Execute the scheduling algorithm
  preemptive_priority_scheduling_with_aging(processes, n);

  // Print the results
  print_results(processes, n);

  return 0;
}