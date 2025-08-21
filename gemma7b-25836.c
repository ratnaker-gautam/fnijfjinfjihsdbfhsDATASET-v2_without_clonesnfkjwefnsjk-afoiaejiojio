//Gemma-7B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_PROCESSES 5

struct Process {
  int id;
  int arrivalTime;
  int burstTime;
  int completionTime;
  int waitingTime;
};

void simulateRoundRobin(struct Process processes[]) {
  int currentProcess = 0;
  int timeQuantum = 5;
  int time = processes[0].arrivalTime;

  while (!processes[NUM_PROCESSES - 1].completionTime) {
    for (int i = 0; i < NUM_PROCESSES; i++) {
      if (processes[i].arrivalTime <= time && processes[i].burstTime > 0) {
        processes[currentProcess].burstTime--;
        time++;

        if (processes[currentProcess].burstTime == 0) {
          processes[currentProcess].completionTime = time;
          processes[currentProcess].waitingTime = time - processes[currentProcess].arrivalTime;
          currentProcess = (currentProcess + 1) % NUM_PROCESSES;
        }
      }
    }

    time++;
  }
}

int main() {
  struct Process processes[NUM_PROCESSES] = {
    {1, 0, 8, 0, 0},
    {2, 2, 4, 0, 0},
    {3, 4, 6, 0, 0},
    {4, 6, 2, 0, 0},
    {5, 8, 3, 0, 0}
  };

  simulateRoundRobin(processes);

  for (int i = 0; i < NUM_PROCESSES; i++) {
    printf("Process ID: %d, Completion Time: %d, Waiting Time: %d\n", processes[i].id, processes[i].completionTime, processes[i].waitingTime);
  }

  return 0;
}