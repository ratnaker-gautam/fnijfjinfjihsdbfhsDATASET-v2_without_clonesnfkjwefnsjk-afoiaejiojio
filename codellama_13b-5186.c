//Code Llama-13B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PROCESSES 10
#define MAX_TIME 100

typedef struct {
  int pid;
  int arrival_time;
  int burst_time;
  int turnaround_time;
  int waiting_time;
  int priority;
} Process;

void print_process(Process p) {
  printf("PID: %d, Arrival Time: %d, Burst Time: %d, Turnaround Time: %d, Waiting Time: %d, Priority: %d\n", p.pid, p.arrival_time, p.burst_time, p.turnaround_time, p.waiting_time, p.priority);
}

void cpu_scheduling(Process* processes, int num_processes) {
  int total_burst_time = 0;
  int total_turnaround_time = 0;
  int total_waiting_time = 0;
  for (int i = 0; i < num_processes; i++) {
    total_burst_time += processes[i].burst_time;
    total_turnaround_time += processes[i].turnaround_time;
    total_waiting_time += processes[i].waiting_time;
  }
  printf("Total Burst Time: %d\n", total_burst_time);
  printf("Total Turnaround Time: %d\n", total_turnaround_time);
  printf("Total Waiting Time: %d\n", total_waiting_time);
}

int main() {
  Process processes[MAX_PROCESSES];
  int num_processes = 0;
  int total_burst_time = 0;
  int total_turnaround_time = 0;
  int total_waiting_time = 0;
  for (int i = 0; i < MAX_PROCESSES; i++) {
    processes[i].pid = i;
    processes[i].arrival_time = rand() % MAX_TIME;
    processes[i].burst_time = rand() % MAX_TIME;
    processes[i].turnaround_time = processes[i].burst_time;
    processes[i].waiting_time = processes[i].turnaround_time - processes[i].burst_time;
    processes[i].priority = rand() % 10;
    total_burst_time += processes[i].burst_time;
    total_turnaround_time += processes[i].turnaround_time;
    total_waiting_time += processes[i].waiting_time;
  }
  printf("Total Burst Time: %d\n", total_burst_time);
  printf("Total Turnaround Time: %d\n", total_turnaround_time);
  printf("Total Waiting Time: %d\n", total_waiting_time);
  for (int i = 0; i < MAX_PROCESSES; i++) {
    print_process(processes[i]);
  }
  cpu_scheduling(processes, MAX_PROCESSES);
  return 0;
}