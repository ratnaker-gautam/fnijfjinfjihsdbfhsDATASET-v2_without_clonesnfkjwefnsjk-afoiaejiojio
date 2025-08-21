//Gemma-7B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PROCESSES 5

struct Process {
  int process_id;
  int arrival_time;
  int service_time;
  int completion_time;
  int waiting_time;
  int turn_around_time;
};

void calculate_cpu_scheduling_algorithm(struct Process processes[])
{
  int i, j, total_time = 0, completed_processes = 0;
  processes[0].completion_time = processes[0].arrival_time + processes[0].service_time;
  completed_processes++;

  for (i = 1; i < MAX_PROCESSES; i++)
  {
    processes[i].completion_time = processes[i].arrival_time + processes[i].service_time;
    completed_processes++;

    if (processes[i].completion_time > total_time)
    {
      total_time = processes[i].completion_time;
    }
  }

  for (i = 0; i < MAX_PROCESSES; i++)
  {
    processes[i].waiting_time = processes[i].arrival_time - processes[i].completion_time;
    processes[i].turn_around_time = processes[i].waiting_time + processes[i].service_time;
  }
}

int main()
{
  struct Process processes[MAX_PROCESSES];

  // Initialize processes
  processes[0].process_id = 1;
  processes[0].arrival_time = 0;
  processes[0].service_time = 5;

  processes[1].process_id = 2;
  processes[1].arrival_time = 2;
  processes[1].service_time = 4;

  processes[2].process_id = 3;
  processes[2].arrival_time = 3;
  processes[2].service_time = 3;

  processes[3].process_id = 4;
  processes[3].arrival_time = 4;
  processes[3].service_time = 2;

  processes[4].process_id = 5;
  processes[4].arrival_time = 5;
  processes[4].service_time = 6;

  // Calculate CPU scheduling algorithm
  calculate_cpu_scheduling_algorithm(processes);

  // Print results
  for (int i = 0; i < MAX_PROCESSES; i++)
  {
    printf("Process ID: %d, Completion Time: %d, Waiting Time: %d, Turnaround Time: %d\n", processes[i].process_id, processes[i].completion_time, processes[i].waiting_time, processes[i].turn_around_time);
  }

  return 0;
}