//Gemma-7B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>

#define MAX_PROCESS 5

typedef struct process {
  int pid;
  char name[20];
  int cpu_burst;
  int waiting_time;
  int turnaround_time;
} process;

process processes[MAX_PROCESS];

void calculate_waiting_time(int i) {
  processes[i].waiting_time = 0;
  for (int j = 0; j < i; j++) {
    processes[i].waiting_time += processes[j].cpu_burst;
  }
}

void calculate_turnaround_time(int i) {
  processes[i].turnaround_time = processes[i].waiting_time + processes[i].cpu_burst;
}

void display_processes() {
  printf("Process ID\tName\tCPU Burst\tWaiting Time\tTurnaround Time\n");
  for (int i = 0; i < MAX_PROCESS; i++) {
    printf("%d\t%s\t%d\t%d\t%d\n", processes[i].pid, processes[i].name, processes[i].cpu_burst, processes[i].waiting_time, processes[i].turnaround_time);
  }
}

int main() {
  // Create processes
  processes[0].pid = 1;
  strcpy(processes[0].name, "Process A");
  processes[0].cpu_burst = 5;

  processes[1].pid = 2;
  strcpy(processes[1].name, "Process B");
  processes[1].cpu_burst = 3;

  processes[2].pid = 3;
  strcpy(processes[2].name, "Process C");
  processes[2].cpu_burst = 4;

  processes[3].pid = 4;
  strcpy(processes[3].name, "Process D");
  processes[3].cpu_burst = 2;

  processes[4].pid = 5;
  strcpy(processes[4].name, "Process E");
  processes[4].cpu_burst = 6;

  // Calculate waiting time and turnaround time
  for (int i = 0; i < MAX_PROCESS; i++) {
    calculate_waiting_time(i);
    calculate_turnaround_time(i);
  }

  // Display processes
  display_processes();

  return 0;
}