//Gemma-7B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PROCESS 5

typedef struct Process {
  int process_id;
  int arrival_time;
  int service_time;
  int waiting_time;
  int turn_around_time;
} Process;

void calculate_waiting_time(Process *process) {
  process->waiting_time = process->arrival_time - process->service_time;
}

void calculate_turn_around_time(Process *process) {
  process->turn_around_time = process->waiting_time + process->service_time;
}

void print_process(Process *process) {
  printf("Process ID: %d\n", process->process_id);
  printf("Arrival Time: %d\n", process->arrival_time);
  printf("Service Time: %d\n", process->service_time);
  printf("Waiting Time: %d\n", process->waiting_time);
  printf("Turnaround Time: %d\n", process->turn_around_time);
  printf("\n");
}

int main() {
  Process processes[MAX_PROCESS];
  int i;

  // Create processes
  for (i = 0; i < MAX_PROCESS; i++) {
    processes[i].process_id = i + 1;
    processes[i].arrival_time = rand() % 10;
    processes[i].service_time = rand() % 5;
  }

  // Calculate waiting time and turnaround time
  for (i = 0; i < MAX_PROCESS; i++) {
    calculate_waiting_time(&processes[i]);
    calculate_turn_around_time(&processes[i]);
  }

  // Print processes
  for (i = 0; i < MAX_PROCESS; i++) {
    print_process(&processes[i]);
  }

  return 0;
}