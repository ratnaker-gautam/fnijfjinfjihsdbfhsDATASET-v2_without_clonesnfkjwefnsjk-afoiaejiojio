//Gemma-7B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PROCESS_NUM 5
#define MAX_CPU_TIME 10

typedef struct Process {
  int process_id;
  int arrival_time;
  int cpu_burst_time;
  int waiting_time;
  int turnaround_time;
} Process;

void calculate_cpu_scheduling_algorithm(Process processes[]) {
  int i, j, total_waiting_time = 0, total_turnaround_time = 0;
  processes[0].waiting_time = 0;

  for (i = 1; i < MAX_PROCESS_NUM; i++) {
    processes[i].waiting_time = processes[i - 1].waiting_time + processes[i - 1].cpu_burst_time;
    total_waiting_time += processes[i].waiting_time;
  }

  for (i = 0; i < MAX_PROCESS_NUM; i++) {
    processes[i].turnaround_time = processes[i].waiting_time + processes[i].cpu_burst_time;
    total_turnaround_time += processes[i].turnaround_time;
  }

  printf("Total Waiting Time: %d\n", total_waiting_time);
  printf("Total Turnaround Time: %d\n", total_turnaround_time);
}

int main() {
  Process processes[MAX_PROCESS_NUM];
  int i, time_quantum = 2;

  // Generate processes
  for (i = 0; i < MAX_PROCESS_NUM; i++) {
    processes[i].process_id = i + 1;
    processes[i].arrival_time = rand() % MAX_CPU_TIME;
    processes[i].cpu_burst_time = rand() % MAX_CPU_TIME;
  }

  // Calculate CPU scheduling algorithm
  calculate_cpu_scheduling_algorithm(processes);

  // Print results
  printf("Process ID\tArrival Time\tCPU Burst Time\tWaiting Time\tTurnaround Time\n");
  for (i = 0; i < MAX_PROCESS_NUM; i++) {
    printf("%d\t%d\t%d\t%d\t%d\n", processes[i].process_id, processes[i].arrival_time, processes[i].cpu_burst_time, processes[i].waiting_time, processes[i].turnaround_time);
  }

  return 0;
}