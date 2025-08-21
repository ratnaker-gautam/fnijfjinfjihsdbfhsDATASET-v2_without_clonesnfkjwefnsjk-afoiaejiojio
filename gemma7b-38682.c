//Gemma-7B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>

#define MAX_PROCESSORS 4
#define MAX_QUEUE_SIZE 10

typedef struct Process {
  int id;
  int arrivalTime;
  int burstTime;
  int remainingTime;
  int queuePosition;
} Process;

void roundRobin(Process processes[], int numProcesses) {
  int i = 0;
  for (int timeQuantum = 0; processes[i].remainingTime > 0 && timeQuantum < MAX_QUEUE_SIZE; timeQuantum++) {
    processes[i].remainingTime--;
    if (processes[i].remainingTime == 0) {
      processes[i].queuePosition = -1;
    }
    i = (i + 1) % numProcesses;
  }
}

int main() {
  Process processes[MAX_PROCESSORS];
  processes[0].id = 0;
  processes[0].arrivalTime = 0;
  processes[0].burstTime = 5;
  processes[0].remainingTime = 5;
  processes[0].queuePosition = 0;

  processes[1].id = 1;
  processes[1].arrivalTime = 2;
  processes[1].burstTime = 3;
  processes[1].remainingTime = 3;
  processes[1].queuePosition = 1;

  processes[2].id = 2;
  processes[2].arrivalTime = 4;
  processes[2].burstTime = 2;
  processes[2].remainingTime = 2;
  processes[2].queuePosition = 2;

  roundRobin(processes, 3);

  for (int i = 0; i < MAX_PROCESSORS; i++) {
    if (processes[i].queuePosition != -1) {
      printf("Process %d finished at time quantum %d\n", processes[i].id, processes[i].queuePosition);
    }
  }

  return 0;
}