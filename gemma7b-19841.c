//Gemma-7B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PROCESSES 5
#define MAX_TIME 10

struct process {
  int id;
  int arrivalTime;
  int burstTime;
  int remainingTime;
  int status;
};

void simulate() {
  struct process processes[MAX_PROCESSES];
  int i, j, time = 0, quantum = 2;

  // Create processes
  for (i = 0; i < MAX_PROCESSES; i++) {
    processes[i].id = i + 1;
    processes[i].arrivalTime = rand() % MAX_TIME;
    processes[i].burstTime = rand() % MAX_TIME;
    processes[i].remainingTime = processes[i].burstTime;
    processes[i].status = 0;
  }

  // Simulate time
  while (!processes[0].status && time < MAX_TIME) {
    for (i = 0; i < MAX_PROCESSES; i++) {
      if (processes[i].status == 0 && processes[i].remainingTime > 0) {
        processes[i].remainingTime--;
        time++;
      }
    }

    // Preemption
    for (i = 0; i < MAX_PROCESSES; i++) {
      if (processes[i].status == 0 && processes[i].remainingTime > quantum) {
        processes[i].remainingTime -= quantum;
        processes[i].status = 1;
      }
    }
  }

  // Print results
  for (i = 0; i < MAX_PROCESSES; i++) {
    printf("Process %d: Execution Time = %d\n", processes[i].id, time - processes[i].arrivalTime);
  }
}

int main() {
  simulate();
  return 0;
}