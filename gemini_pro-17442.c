//GEMINI-pro DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

typedef struct {
  int pid;        // Process ID
  int arrival_time; // Arrival time in ms
  int burst_time;  // Burst time in ms
  int priority;    // Priority (higher number = higher priority)
  int remaining_time; // Remaining burst time
  int waiting_time;  // Waiting time in ms
  int turnaround_time; // Turnaround time in ms
  int completion_time; // Completion time in ms
} Process;

// Function to compare processes by arrival time
int compare_by_arrival_time(const void* a, const void* b) {
  const Process* p1 = (const Process*)a;
  const Process* p2 = (const Process*)b;
  return p1->arrival_time - p2->arrival_time;
}

// Function to compare processes by priority
int compare_by_priority(const void* a, const void* b) {
  const Process* p1 = (const Process*)a;
  const Process* p2 = (const Process*)b;
  return p2->priority - p1->priority;
}

// Function to find the next process to execute
Process* get_next_process(Process* processes, int num_processes, int current_time) {
  int i;
  Process* next_process = NULL;

  // Find the first process that has arrived and is not completed
  for (i = 0; i < num_processes; i++) {
    if (processes[i].arrival_time <= current_time && processes[i].remaining_time > 0) {
      next_process = &processes[i];
      break;
    }
  }

  // If no process is found, return NULL
  return next_process;
}

// Function to execute the next process
void execute_process(Process* process, int time_slice) {
  // Reduce the process's remaining time by the time slice
  process->remaining_time -= time_slice;

  // If the process has completed, update its completion time
  if (process->remaining_time <= 0) {
    process->completion_time = time_slice;
  }
}

// Function to calculate the average waiting time and turnaround time
void calculate_averages(Process* processes, int num_processes) {
  int i;
  float avg_waiting_time = 0.0;
  float avg_turnaround_time = 0.0;

  // Calculate the waiting time and turnaround time for each process
  for (i = 0; i < num_processes; i++) {
    processes[i].waiting_time = processes[i].completion_time - processes[i].arrival_time - processes[i].burst_time;
    processes[i].turnaround_time = processes[i].completion_time - processes[i].arrival_time;

    // Accumulate the waiting time and turnaround time for the averages
    avg_waiting_time += processes[i].waiting_time;
    avg_turnaround_time += processes[i].turnaround_time;
  }

  // Calculate the average waiting time and turnaround time
  avg_waiting_time /= num_processes;
  avg_turnaround_time /= num_processes;

  // Print the average waiting time and turnaround time
  printf("Average waiting time: %.2f ms\n", avg_waiting_time);
  printf("Average turnaround time: %.2f ms\n", avg_turnaround_time);
}

int main() {
  // Initialize the processes
  Process processes[] = {
    {1, 0, 4, 1},
    {2, 2, 6, 2},
    {3, 4, 5, 3},
    {4, 6, 3, 4},
    {5, 8, 2, 5},
  };

  // Sort the processes by arrival time
  qsort(processes, sizeof(processes) / sizeof(processes[0]), sizeof(Process), compare_by_arrival_time);

  // Set the current time to 0
  int current_time = 0;

  // Execute the processes in a round-robin fashion
  while (true) {
    // Get the next process to execute
    Process* next_process = get_next_process(processes, sizeof(processes) / sizeof(processes[0]), current_time);

    // If no process is found, break out of the loop
    if (next_process == NULL) {
      break;
    }

    // Execute the process
    execute_process(next_process, 1);

    // Update the current time
    current_time++;
  }

  // Calculate the average waiting time and turnaround time
  calculate_averages(processes, sizeof(processes) / sizeof(processes[0]));

  return 0;
}