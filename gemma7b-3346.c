//Gemma-7B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PROCESS 5
#define MAX_TIME 10

int main() {
  int i, j, k, time, quantum, completed = 0, processes[MAX_PROCESS] = {0},
    burst_time[MAX_PROCESS] = {0}, waiting_time[MAX_PROCESS] = {0}, turnaround_time[MAX_PROCESS] = {0};

  // Randomly generate burst time for each process
  for (i = 0; i < MAX_PROCESS; i++) {
    burst_time[i] = rand() % MAX_TIME;
  }

  // Set the quantum
  quantum = rand() % MAX_TIME;

  // Simulate the scheduling algorithm
  while (!completed) {
    time = 0;
    for (i = 0; i < MAX_PROCESS; i++) {
      if (processes[i] && time >= waiting_time[i]) {
        processes[i] = 0;
        completed++;
      } else {
        waiting_time[i] += quantum;
      }
    }
    time++;
  }

  // Calculate the waiting time, turnaround time, and average waiting time
  for (i = 0; i < MAX_PROCESS; i++) {
    waiting_time[i] = waiting_time[i] - burst_time[i];
    turnaround_time[i] = waiting_time[i] + burst_time[i];
  }

  // Print the results
  for (i = 0; i < MAX_PROCESS; i++) {
    printf("Process %d: \n", i + 1);
    printf("  Burst time: %d\n", burst_time[i]);
    printf("  Waiting time: %d\n", waiting_time[i]);
    printf("  Turnaround time: %d\n", turnaround_time[i]);
    printf("\n");
  }

  return 0;
}