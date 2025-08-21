//Gemma-7B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define MAX_PROCESSES 5

struct process {
  int pid;
  char name[20];
  int cpu_burst;
  int waiting_time;
  int turnaround_time;
};

void roundrobin(struct process processes[], int num_processes) {
  int current_process = 0;
  int time_quantum = 5;
  while (num_processes > 0) {
    processes[current_process].waiting_time--;
    if (processes[current_process].waiting_time == 0) {
      processes[current_process].turnaround_time = time_quantum + processes[current_process].cpu_burst;
      num_processes--;
      current_process = (current_process + 1) % num_processes;
    } else {
      current_process = (current_process + 1) % num_processes;
    }
  }
}

int main() {
  struct process processes[MAX_PROCESSES];

  processes[0].pid = 1;
  strcpy(processes[0].name, "Process A");
  processes[0].cpu_burst = 8;
  processes[0].waiting_time = 3;

  processes[1].pid = 2;
  strcpy(processes[1].name, "Process B");
  processes[1].cpu_burst = 10;
  processes[1].waiting_time = 2;

  processes[2].pid = 3;
  strcpy(processes[2].name, "Process C");
  processes[2].cpu_burst = 6;
  processes[2].waiting_time = 4;

  processes[3].pid = 4;
  strcpy(processes[3].name, "Process D");
  processes[3].cpu_burst = 4;
  processes[3].waiting_time = 1;

  processes[4].pid = 5;
  strcpy(processes[4].name, "Process E");
  processes[4].cpu_burst = 2;
  processes[4].waiting_time = 0;

  roundrobin(processes, MAX_PROCESSES);

  for (int i = 0; i < MAX_PROCESSES; i++) {
    printf("Process: %s, Turnaround Time: %d\n", processes[i].name, processes[i].turnaround_time);
  }

  return 0;
}