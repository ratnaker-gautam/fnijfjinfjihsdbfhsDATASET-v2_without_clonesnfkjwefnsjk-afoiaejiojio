//Gemma-7B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PROCESS 10
#define MAX_TIME 5

typedef struct Process {
  int id;
  int arrival_time;
  int burst_time;
  int waiting_time;
  int turn_around_time;
} Process;

void schedule_processes(Process *processes) {
  // Calculate the total waiting time for each process
  for (int i = 0; i < MAX_PROCESS; i++) {
    processes[i].waiting_time = 0;
    for (int j = 0; j < MAX_PROCESS; j++) {
      if (processes[j].arrival_time < processes[i].arrival_time) {
        processes[i].waiting_time++;
      }
    }
  }

  // Calculate the turn-around time for each process
  for (int i = 0; i < MAX_PROCESS; i++) {
    processes[i].turn_around_time = processes[i].waiting_time + processes[i].burst_time;
  }

  // Print the results
  printf("Process ID\tArrival Time\tBurst Time\tWaiting Time\tTurn-Around Time\n");
  for (int i = 0; i < MAX_PROCESS; i++) {
    printf("%d\t%d\t%d\t%d\t%d\n", processes[i].id, processes[i].arrival_time, processes[i].burst_time, processes[i].waiting_time, processes[i].turn_around_time);
  }
}

int main() {
  Process processes[MAX_PROCESS];

  // Create the processes
  for (int i = 0; i < MAX_PROCESS; i++) {
    processes[i].id = i + 1;
    processes[i].arrival_time = rand() % MAX_TIME;
    processes[i].burst_time = rand() % MAX_TIME;
  }

  // Schedule the processes
  schedule_processes(processes);

  return 0;
}