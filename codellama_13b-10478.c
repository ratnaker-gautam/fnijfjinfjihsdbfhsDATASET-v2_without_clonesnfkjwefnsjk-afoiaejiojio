//Code Llama-13B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Process {
  char name[10];
  int arrival_time;
  int burst_time;
  int priority;
  int wait_time;
  int turnaround_time;
  int completion_time;
} Process;

void printProcesses(Process processes[], int n) {
  for (int i = 0; i < n; i++) {
    printf("%s (%d, %d, %d, %d, %d, %d)\n",
      processes[i].name,
      processes[i].arrival_time,
      processes[i].burst_time,
      processes[i].priority,
      processes[i].wait_time,
      processes[i].turnaround_time,
      processes[i].completion_time);
  }
}

void runSchedulingAlgorithm(Process processes[], int n, int scheduling_algorithm) {
  int current_time = 0;
  int total_wait_time = 0;
  int total_turnaround_time = 0;
  int total_completion_time = 0;

  for (int i = 0; i < n; i++) {
    processes[i].wait_time = 0;
    processes[i].turnaround_time = 0;
    processes[i].completion_time = 0;
  }

  while (1) {
    // Find the next process to run
    int next_process = -1;
    for (int i = 0; i < n; i++) {
      if (processes[i].arrival_time <= current_time && processes[i].completion_time == 0) {
        next_process = i;
        break;
      }
    }

    // If no more processes to run, end the simulation
    if (next_process == -1) {
      break;
    }

    // Run the selected process
    int process_burst_time = processes[next_process].burst_time;
    processes[next_process].wait_time += current_time - processes[next_process].arrival_time;
    processes[next_process].turnaround_time = processes[next_process].wait_time + process_burst_time;
    processes[next_process].completion_time = current_time + process_burst_time;

    // Update the current time
    current_time += process_burst_time;

    // Update the total wait time and turnaround time
    total_wait_time += processes[next_process].wait_time;
    total_turnaround_time += processes[next_process].turnaround_time;
    total_completion_time += processes[next_process].completion_time;

    // Print the current state of the processes
    printProcesses(processes, n);
  }

  // Print the total wait time and turnaround time
  printf("Total wait time: %d\n", total_wait_time);
  printf("Total turnaround time: %d\n", total_turnaround_time);
  printf("Total completion time: %d\n", total_completion_time);
}

int main() {
  // Create an array of processes
  Process processes[] = {
    {"P1", 0, 10, 3, 0, 0, 0},
    {"P2", 0, 5, 2, 0, 0, 0},
    {"P3", 0, 3, 1, 0, 0, 0},
    {"P4", 0, 8, 4, 0, 0, 0},
    {"P5", 0, 4, 5, 0, 0, 0}
  };

  // Run the FCFS scheduling algorithm
  runSchedulingAlgorithm(processes, 5, 0);

  // Run the SJF scheduling algorithm
  runSchedulingAlgorithm(processes, 5, 1);

  // Run the HPF scheduling algorithm
  runSchedulingAlgorithm(processes, 5, 2);

  return 0;
}