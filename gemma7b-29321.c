//Gemma-7B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PROCESS 5

struct process {
  int id;
  int arrival_time;
  int burst_time;
  int waiting_time;
  int turn_around_time;
};

void roundRobin(struct process processes[]) {
  int i = 0;
  int current_time = 0;
  int completed = 0;

  while (!completed) {
    for (i = 0; i < MAX_PROCESS; i++) {
      if (processes[i].arrival_time <= current_time && processes[i].burst_time > 0) {
        processes[i].waiting_time++;
        processes[i].burst_time--;
      }
    }

    current_time++;

    for (i = 0; i < MAX_PROCESS; i++) {
      if (processes[i].burst_time == 0) {
        completed = 1;
        processes[i].turn_around_time = current_time - processes[i].arrival_time;
      }
    }
  }
}

int main() {
  struct process processes[MAX_PROCESS] = {
    {1, 0, 5, 0, 0},
    {2, 2, 4, 0, 0},
    {3, 4, 3, 0, 0},
    {4, 6, 2, 0, 0},
    {5, 8, 1, 0, 0}
  };

  roundRobin(processes);

  for (int i = 0; i < MAX_PROCESS; i++) {
    printf("Process ID: %d, Waiting Time: %d, Turnaround Time: %d\n", processes[i].id, processes[i].waiting_time, processes[i].turn_around_time);
  }

  return 0;
}