//Gemma-7B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define MAX_PROCESSES 5

typedef struct Process {
  int process_id;
  int arrival_time;
  int execution_time;
  int waiting_time;
  int turn_around_time;
} Process;

Process processes[MAX_PROCESSES];

void calculate_waiting_time(int i) {
  processes[i].waiting_time = 0;
  for (int j = 0; j < i; j++) {
    if (processes[j].arrival_time < processes[i].arrival_time) {
      processes[i].waiting_time++;
    }
  }
}

void calculate_turn_around_time(int i) {
  processes[i].turn_around_time = processes[i].execution_time + processes[i].waiting_time;
}

void schedule() {
  int i = 0;
  processes[i].arrival_time = 0;
  processes[i].execution_time = 5;
  calculate_waiting_time(i);
  calculate_turn_around_time(i);
  i++;

  processes[i].arrival_time = 3;
  processes[i].execution_time = 4;
  calculate_waiting_time(i);
  calculate_turn_around_time(i);
  i++;

  processes[i].arrival_time = 2;
  processes[i].execution_time = 3;
  calculate_waiting_time(i);
  calculate_turn_around_time(i);
  i++;

  processes[i].arrival_time = 4;
  processes[i].execution_time = 2;
  calculate_waiting_time(i);
  calculate_turn_around_time(i);

  printf("Process ID\tArrival Time\tExecution Time\tWaiting Time\tTurnaround Time\n");
  for (i = 0; i < MAX_PROCESSES; i++) {
    printf("%d\t\t%d\t\t%d\t\t%d\t\t%d\n", processes[i].process_id, processes[i].arrival_time, processes[i].execution_time, processes[i].waiting_time, processes[i].turn_around_time);
  }
}

int main() {
  schedule();
  return 0;
}