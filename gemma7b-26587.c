//Gemma-7B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PROCESSES 5

typedef struct Process {
  int arrival_time;
  int burst_time;
  int waiting_time;
  int turn_around_time;
  int status;
} Process;

void schedule(Process processes[]) {
  // Calculate the total time quantum
  int total_quantum = 0;
  for (int i = 0; i < MAX_PROCESSES; i++) {
    total_quantum += processes[i].burst_time;
  }

  // Create a round robin queue
  int queue[MAX_PROCESSES];
  processes[0].status = 1;
  queue[0] = 0;

  // Simulate the clock
  int time = processes[0].arrival_time;
  while (!queue[MAX_PROCESSES - 1] || time < total_quantum) {
    // Increment time
    time++;

    // Check if the process is ready
    for (int i = 0; i < MAX_PROCESSES; i++) {
      if (processes[i].status == 0 && processes[i].arrival_time <= time) {
        processes[i].status = 1;
        queue[i] = 1;
      }
    }

    // Execute the process
    if (queue[0]) {
      processes[queue[0]].waiting_time++;
      processes[queue[0]].turn_around_time = time - processes[queue[0]].arrival_time;
      queue[0] = 0;
    }
  }

  // Print the results
  for (int i = 0; i < MAX_PROCESSES; i++) {
    printf("Process %d:\n", i + 1);
    printf("  Arrival Time: %d\n", processes[i].arrival_time);
    printf("  Burst Time: %d\n", processes[i].burst_time);
    printf("  Waiting Time: %d\n", processes[i].waiting_time);
    printf("  Turnaround Time: %d\n", processes[i].turn_around_time);
  }
}

int main() {
  Process processes[MAX_PROCESSES] = {
    {1, 3, 0, 0, 0},
    {2, 4, 0, 0, 0},
    {3, 2, 0, 0, 0},
    {4, 5, 0, 0, 0},
    {5, 1, 0, 0, 0}
  };

  schedule(processes);

  return 0;
}