//Gemma-7B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: brave
#include <stdio.h>
#include <stdlib.h>

#define MAX_PROCESS 10

typedef struct process {
  int process_id;
  int arrival_time;
  int burst_time;
  int waiting_time;
  int turnaround_time;
} process;

process processes[MAX_PROCESS];

void calculate_waiting_time(int i) {
  processes[i].waiting_time = 0;
  for (int j = 0; j < i; j++) {
    processes[i].waiting_time += processes[j].burst_time;
  }
}

void calculate_turnaround_time(int i) {
  processes[i].turnaround_time = processes[i].waiting_time + processes[i].burst_time;
}

void print_process_details(int i) {
  printf("Process ID: %d\n", processes[i].process_id);
  printf("Arrival Time: %d\n", processes[i].arrival_time);
  printf("Burst Time: %d\n", processes[i].burst_time);
  printf("Waiting Time: %d\n", processes[i].waiting_time);
  printf("Turnaround Time: %d\n", processes[i].turnaround_time);
  printf("\n");
}

int main() {
  // Initialize processes
  for (int i = 0; i < MAX_PROCESS; i++) {
    processes[i].process_id = i + 1;
    processes[i].arrival_time = rand() % 10;
    processes[i].burst_time = rand() % 5;
  }

  // Calculate waiting time for each process
  for (int i = 0; i < MAX_PROCESS; i++) {
    calculate_waiting_time(i);
  }

  // Calculate turnaround time for each process
  for (int i = 0; i < MAX_PROCESS; i++) {
    calculate_turnaround_time(i);
  }

  // Print process details
  for (int i = 0; i < MAX_PROCESS; i++) {
    print_process_details(i);
  }

  return 0;
}