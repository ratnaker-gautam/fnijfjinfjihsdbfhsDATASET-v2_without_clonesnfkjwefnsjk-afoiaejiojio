//Gemma-7B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PROCESSES 5
#define MAX_TIME 10

typedef struct Process {
  int process_id;
  int arrival_time;
  int execution_time;
  int completion_time;
} Process;

void roundrobin(Process processes[]) {
  int current_time = 0;
  int processes_completed = 0;

  while (processes_completed < MAX_PROCESSES) {
    for (int i = 0; i < MAX_PROCESSES; i++) {
      if (processes[i].arrival_time <= current_time && processes[i].execution_time > 0) {
        processes[i].execution_time--;
        current_time++;

        if (processes[i].execution_time == 0) {
          processes[i].completion_time = current_time;
          processes_completed++;
        }
      }
    }

    current_time++;
  }
}

int main() {
  Process processes[MAX_PROCESSES];

  for (int i = 0; i < MAX_PROCESSES; i++) {
    processes[i].process_id = i + 1;
    processes[i].arrival_time = rand() % MAX_TIME;
    processes[i].execution_time = rand() % MAX_TIME;
  }

  roundrobin(processes);

  for (int i = 0; i < MAX_PROCESSES; i++) {
    printf("Process ID: %d, Arrival Time: %d, Completion Time: %d\n", processes[i].process_id, processes[i].arrival_time, processes[i].completion_time);
  }

  return 0;
}