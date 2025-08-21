//Gemma-7B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: irregular
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

#define MAX_PROCESSES 10
#define PROCESS_SIZE 100

struct process {
  int id;
  int arrival_time;
  int burst_time;
  int waiting_time;
  int turnaround_time;
  int status;
};

void simulate_cpu_scheduling(struct process processes[]) {
  int i, j, time = 0, quantum = 5, ready_queue[MAX_PROCESSES], completed_processes = 0;

  for (i = 0; i < MAX_PROCESSES; i++) {
    ready_queue[i] = 0;
  }

  while (!completed_processes) {
    for (i = 0; i < MAX_PROCESSES; i++) {
      if (processes[i].status == 0 && processes[i].arrival_time <= time) {
        ready_queue[i] = 1;
      }
    }

    int process_to_schedule = -1;
    for (i = 0; i < MAX_PROCESSES; i++) {
      if (ready_queue[i] && process_to_schedule == -1) {
        process_to_schedule = i;
      }
    }

    if (process_to_schedule != -1) {
      processes[process_to_schedule].status = 1;
      time += processes[process_to_schedule].burst_time;
      processes[process_to_schedule].waiting_time = time - processes[process_to_schedule].arrival_time;
      processes[process_to_schedule].turnaround_time = time - processes[process_to_schedule].arrival_time;
      completed_processes++;
    } else {
      time++;
    }
  }
}

int main() {
  struct process processes[MAX_PROCESSES];

  for (int i = 0; i < MAX_PROCESSES; i++) {
    processes[i].id = i + 1;
    processes[i].arrival_time = rand() % PROCESS_SIZE;
    processes[i].burst_time = rand() % PROCESS_SIZE;
    processes[i].waiting_time = 0;
    processes[i].turnaround_time = 0;
    processes[i].status = 0;
  }

  simulate_cpu_scheduling(processes);

  for (int i = 0; i < MAX_PROCESSES; i++) {
    printf("Process ID: %d, Waiting Time: %d, Turnaround Time: %d\n", processes[i].id, processes[i].waiting_time, processes[i].turnaround_time);
  }

  return 0;
}