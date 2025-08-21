//Gemma-7B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PROCESSES 5
#define MAX_QUEUE_SIZE 10

typedef struct Process {
  int process_id;
  char name[20];
  int burst_time;
  int remaining_time;
  int queue_position;
} Process;

void round_robin(Process *processes, int num_processes) {
  int current_time = 0;
  int i = 0;
  processes[i].remaining_time = processes[i].burst_time;

  while (current_time < processes[0].burst_time) {
    for (i = 0; i < num_processes; i++) {
      if (processes[i].remaining_time > 0) {
        processes[i].remaining_time--;
        current_time++;
      }
    }

    printf("Time: %d\n", current_time);
  }
}

int main() {
  Process processes[MAX_PROCESSES];
  int num_processes = 0;

  // Create processes
  processes[num_processes].process_id = num_processes++;
  strcpy(processes[num_processes].name, "Process A");
  processes[num_processes].burst_time = 5;
  processes[num_processes].remaining_time = processes[num_processes].burst_time;

  processes[num_processes].process_id = num_processes++;
  strcpy(processes[num_processes].name, "Process B");
  processes[num_processes].burst_time = 8;
  processes[num_processes].remaining_time = processes[num_processes].burst_time;

  processes[num_processes].process_id = num_processes++;
  strcpy(processes[num_processes].name, "Process C");
  processes[num_processes].burst_time = 3;
  processes[num_processes].remaining_time = processes[num_processes].burst_time;

  round_robin(processes, num_processes);

  return 0;
}