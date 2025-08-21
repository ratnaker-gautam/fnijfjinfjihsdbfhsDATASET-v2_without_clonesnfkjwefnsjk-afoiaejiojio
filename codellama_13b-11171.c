//Code Llama-13B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_PROCESSES 10
#define MAX_CPU_CYCLES 100

typedef struct {
  int pid;
  int arrival_time;
  int burst_time;
  int priority;
  int turnaround_time;
  int waiting_time;
  int completion_time;
} process_t;

void print_processes(process_t processes[], int num_processes) {
  for (int i = 0; i < num_processes; i++) {
    printf("Process %d: arrival time = %d, burst time = %d, priority = %d\n",
           processes[i].pid, processes[i].arrival_time, processes[i].burst_time,
           processes[i].priority);
  }
}

void shape_shifting_scheduler(process_t processes[], int num_processes) {
  int current_time = 0;
  int num_completed_processes = 0;
  int num_remaining_processes = num_processes;

  while (num_remaining_processes > 0) {
    // Find the next process to schedule
    int next_process_index = 0;
    int next_process_arrival_time = processes[0].arrival_time;
    for (int i = 1; i < num_processes; i++) {
      if (processes[i].arrival_time < next_process_arrival_time) {
        next_process_index = i;
        next_process_arrival_time = processes[i].arrival_time;
      }
    }

    // Schedule the process
    process_t *next_process = &processes[next_process_index];
    current_time = next_process->arrival_time;
    next_process->turnaround_time = current_time;
    next_process->waiting_time = current_time - next_process->arrival_time;
    next_process->completion_time = current_time + next_process->burst_time;

    // Update the completion times of the remaining processes
    for (int i = 0; i < num_processes; i++) {
      if (i != next_process_index) {
        processes[i].turnaround_time += next_process->burst_time;
        processes[i].waiting_time += next_process->burst_time;
        processes[i].completion_time += next_process->burst_time;
      }
    }

    // Print the process details
    printf("Current time = %d, Process %d: arrival time = %d, burst time = %d, priority = %d\n",
           current_time, next_process->pid, next_process->arrival_time,
           next_process->burst_time, next_process->priority);

    // Update the current time and number of remaining processes
    current_time += next_process->burst_time;
    num_remaining_processes--;
  }
}

int main() {
  srand(time(NULL));

  process_t processes[NUM_PROCESSES];
  for (int i = 0; i < NUM_PROCESSES; i++) {
    processes[i].pid = i + 1;
    processes[i].arrival_time = rand() % MAX_CPU_CYCLES;
    processes[i].burst_time = rand() % MAX_CPU_CYCLES + 1;
    processes[i].priority = rand() % 3;
  }

  print_processes(processes, NUM_PROCESSES);
  shape_shifting_scheduler(processes, NUM_PROCESSES);

  return 0;
}