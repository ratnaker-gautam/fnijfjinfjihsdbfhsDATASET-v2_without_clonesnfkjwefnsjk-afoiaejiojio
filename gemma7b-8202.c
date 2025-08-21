//Gemma-7B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PROCESS 10

struct Process {
  int process_id;
  int arrival_time;
  int burst_time;
  int waiting_time;
  int turnaround_time;
  int status;
};

void simulate_cpu(struct Process processes[], int num_processes) {
  // Calculate the total time
  int total_time = 0;

  // Round robin scheduling
  for (int current_time = 0; current_time < total_time; current_time++) {
    for (int i = 0; i < num_processes; i++) {
      if (processes[i].status == 0 && processes[i].arrival_time <= current_time) {
        processes[i].status = 1;
        processes[i].waiting_time++;
        processes[i].turnaround_time = current_time + processes[i].burst_time;
      }
    }
  }

  // Print the results
  for (int i = 0; i < num_processes; i++) {
    printf("Process ID: %d, Waiting Time: %d, Turnaround Time: %d\n", processes[i].process_id, processes[i].waiting_time, processes[i].turnaround_time);
  }
}

int main() {
  // Create an array of processes
  struct Process processes[MAX_PROCESS];

  // Initialize the processes
  processes[0].process_id = 1;
  processes[0].arrival_time = 0;
  processes[0].burst_time = 5;

  processes[1].process_id = 2;
  processes[1].arrival_time = 2;
  processes[1].burst_time = 4;

  processes[2].process_id = 3;
  processes[2].arrival_time = 3;
  processes[2].burst_time = 3;

  // Simulate the CPU
  simulate_cpu(processes, 3);

  return 0;
}