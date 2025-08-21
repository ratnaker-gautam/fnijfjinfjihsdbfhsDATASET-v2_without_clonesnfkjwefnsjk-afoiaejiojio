//Gemma-7B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PROCESSES 5

typedef struct process {
  int id;
  int arrival_time;
  int burst_time;
  int waiting_time;
  int turnaround_time;
} process;

process processes[MAX_PROCESSES];

void schedule() {
  int i, j, current_time = 0, completed = 0;
  processes[0].waiting_time = processes[0].arrival_time;

  for (i = 1; i < MAX_PROCESSES; i++) {
    processes[i].waiting_time = current_time - processes[i].arrival_time;
  }

  while (!completed) {
    for (i = 0; i < MAX_PROCESSES; i++) {
      if (processes[i].waiting_time <= current_time && processes[i].burst_time > 0) {
        processes[i].burst_time--;
        current_time++;

        if (processes[i].burst_time == 0) {
          completed = 1;
          processes[i].turnaround_time = current_time - processes[i].arrival_time;
          printf("Process %d completed with turnaround time %d\n", processes[i].id, processes[i].turnaround_time);
        }
      }
    }

    current_time++;
  }
}

int main() {
  int i;

  for (i = 0; i < MAX_PROCESSES; i++) {
    processes[i].id = i + 1;
    processes[i].arrival_time = rand() % 10;
    processes[i].burst_time = rand() % 5;
  }

  schedule();

  return 0;
}