//Gemma-7B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: synchronous
#include <stdlib.h>
#include <stdio.h>

#define MAX_PROCESSORS 4

struct process {
  int id;
  int arrival_time;
  int burst_time;
  int waiting_time;
  int turnaround_time;
};

void schedule(struct process processes[], int num_processes) {
  int i, j, current_time = 0, quantum = 2;
  struct process *current_process = NULL;

  for (i = 0; i < num_processes; i++) {
    processes[i].waiting_time = processes[i].arrival_time - current_time;
  }

  while (current_process == NULL || processes[current_process->id].burst_time > 0) {
    for (i = 0; i < num_processes; i++) {
      if (processes[i].waiting_time <= quantum && processes[i].burst_time > 0) {
        if (current_process == NULL || processes[i].arrival_time < processes[current_process->id].arrival_time) {
          current_process = &processes[i];
        }
      }
    }

    if (current_process) {
      current_process->burst_time--;
      current_time++;
    }
  }
}

int main() {
  struct process processes[] = {
    {1, 0, 5, 0, 0},
    {2, 2, 4, 0, 0},
    {3, 4, 3, 0, 0},
    {4, 6, 2, 0, 0}
  };

  schedule(processes, 4);

  for (int i = 0; i < 4; i++) {
    printf("Process %d: Waiting time = %d, Turnaround time = %d\n", processes[i].id, processes[i].waiting_time, processes[i].turnaround_time);
  }

  return 0;
}