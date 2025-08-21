//Gemma-7B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PROCESS 5

typedef struct Process {
  int id;
  int burst_time;
  int waiting_time;
  int turnaround_time;
} Process;

void calculate_waiting_time(Process *process) {
  process->waiting_time = process->burst_time - 1;
}

void calculate_turnaround_time(Process *process) {
  process->turnaround_time = process->waiting_time + process->burst_time;
}

void simulate_cpu(Process *process) {
  process->waiting_time--;
  printf("Process %d is waiting...\n", process->id);
  sleep(process->burst_time);
  printf("Process %d is completed.\n", process->id);
}

int main() {
  Process processes[MAX_PROCESS];

  for (int i = 0; i < MAX_PROCESS; i++) {
    processes[i].id = i + 1;
    processes[i].burst_time = rand() % 5 + 1;
  }

  for (int i = 0; i < MAX_PROCESS; i++) {
    calculate_waiting_time(&processes[i]);
    calculate_turnaround_time(&processes[i]);
  }

  printf("Process Scheduling Algorithm\n");
  for (int i = 0; i < MAX_PROCESS; i++) {
    printf("Process %d: ", processes[i].id);
    printf("Waiting Time: %d, ", processes[i].waiting_time);
    printf("Turnaround Time: %d\n", processes[i].turnaround_time);
  }

  return 0;
}