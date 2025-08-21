//GEMINI-pro DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>

// Define the process structure
typedef struct {
  int arrival_time;
  int burst_time;
  int priority;
  int process_id;
} process;

// Define the scheduling algorithm
typedef int (*scheduling_algorithm)(process[], int, int);

// First-come, first-served (FCFS) scheduling algorithm
int fcfs(process p[], int n, int time_quantum) {
  int current_time = 0;
  int completed = 0;

  while (completed < n) {
    // Find the next process to run
    int next_process = -1;
    for (int i = 0; i < n; i++) {
      if (p[i].arrival_time <= current_time && p[i].burst_time > 0) {
        if (next_process == -1 || p[i].arrival_time < p[next_process].arrival_time) {
          next_process = i;
        }
      }
    }

    // If there is no process to run, increment the time
    if (next_process == -1) {
      current_time++;
      continue;
    }

    // Run the next process
    p[next_process].burst_time -= time_quantum;
    current_time += time_quantum;

    // If the process has finished, mark it as completed
    if (p[next_process].burst_time <= 0) {
      completed++;
    }
  }

  return current_time;
}

// Shortest job first (SJF) scheduling algorithm
int sjf(process p[], int n, int time_quantum) {
  int current_time = 0;
  int completed = 0;

  while (completed < n) {
    // Find the next process to run
    int next_process = -1;
    for (int i = 0; i < n; i++) {
      if (p[i].arrival_time <= current_time && p[i].burst_time > 0) {
        if (next_process == -1 || p[i].burst_time < p[next_process].burst_time) {
          next_process = i;
        }
      }
    }

    // If there is no process to run, increment the time
    if (next_process == -1) {
      current_time++;
      continue;
    }

    // Run the next process
    p[next_process].burst_time -= time_quantum;
    current_time += time_quantum;

    // If the process has finished, mark it as completed
    if (p[next_process].burst_time <= 0) {
      completed++;
    }
  }

  return current_time;
}

// Priority scheduling algorithm
int priority(process p[], int n, int time_quantum) {
  int current_time = 0;
  int completed = 0;

  while (completed < n) {
    // Find the next process to run
    int next_process = -1;
    for (int i = 0; i < n; i++) {
      if (p[i].arrival_time <= current_time && p[i].burst_time > 0) {
        if (next_process == -1 || p[i].priority < p[next_process].priority) {
          next_process = i;
        }
      }
    }

    // If there is no process to run, increment the time
    if (next_process == -1) {
      current_time++;
      continue;
    }

    // Run the next process
    p[next_process].burst_time -= time_quantum;
    current_time += time_quantum;

    // If the process has finished, mark it as completed
    if (p[next_process].burst_time <= 0) {
      completed++;
    }
  }

  return current_time;
}

int main() {
  // Initialize the process array
  process p[] = {
    {0, 5, 3, 1},
    {1, 7, 1, 2},
    {2, 9, 2, 3}
  };

  // Print the initial state of the process array
  printf("Initial process array:\n");
  for (int i = 0; i < 3; i++) {
    printf("Process %d: arrival time = %d, burst time = %d, priority = %d\n",
      p[i].process_id, p[i].arrival_time, p[i].burst_time, p[i].priority);
  }

  // Run the FCFS scheduling algorithm
  int fcfs_time = fcfs(p, 3, 2);

  // Print the final state of the process array after FCFS
  printf("\nFinal process array after FCFS:\n");
  for (int i = 0; i < 3; i++) {
    printf("Process %d: arrival time = %d, burst time = %d, priority = %d\n",
      p[i].process_id, p[i].arrival_time, p[i].burst_time, p[i].priority);
  }

  // Run the SJF scheduling algorithm
  int sjf_time = sjf(p, 3, 2);

  // Print the final state of the process array after SJF
  printf("\nFinal process array after SJF:\n");
  for (int i = 0; i < 3; i++) {
    printf("Process %d: arrival time = %d, burst time = %d, priority = %d\n",
      p[i].process_id, p[i].arrival_time, p[i].burst_time, p[i].priority);
  }

  // Run the priority scheduling algorithm
  int priority_time = priority(p, 3, 2);

  // Print the final state of the process array after priority
  printf("\nFinal process array after priority:\n");
  for (int i = 0; i < 3; i++) {
    printf("Process %d: arrival time = %d, burst time = %d, priority = %d\n",
      p[i].process_id, p[i].arrival_time, p[i].burst_time, p[i].priority);
  }

  // Print the total time taken by each scheduling algorithm
  printf("\nTotal time taken by FCFS: %d\n", fcfs_time);
  printf("Total time taken by SJF: %d\n", sjf_time);
  printf("Total time taken by priority: %d\n", priority_time);

  return 0;
}