//Code Llama-13B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: funny
#include <stdio.h>
#include <stdlib.h>

typedef struct {
  int pid;
  int burst_time;
  int arrival_time;
} Process;

void print_processes(Process *processes, int num_processes) {
  printf("Processes:\n");
  for (int i = 0; i < num_processes; i++) {
    printf("  %d: %d %d\n", processes[i].pid, processes[i].arrival_time, processes[i].burst_time);
  }
}

void print_schedule(Process *processes, int num_processes, int *schedule) {
  printf("Schedule:\n");
  for (int i = 0; i < num_processes; i++) {
    printf("  %d: %d\n", processes[i].pid, schedule[i]);
  }
}

int calculate_total_burst_time(Process *processes, int num_processes, int *schedule) {
  int total_burst_time = 0;
  for (int i = 0; i < num_processes; i++) {
    total_burst_time += schedule[i];
  }
  return total_burst_time;
}

int calculate_total_turnaround_time(Process *processes, int num_processes, int *schedule) {
  int total_turnaround_time = 0;
  for (int i = 0; i < num_processes; i++) {
    total_turnaround_time += schedule[i] + processes[i].arrival_time;
  }
  return total_turnaround_time;
}

int calculate_average_turnaround_time(Process *processes, int num_processes, int *schedule) {
  return calculate_total_turnaround_time(processes, num_processes, schedule) / num_processes;
}

int calculate_average_waiting_time(Process *processes, int num_processes, int *schedule) {
  int total_waiting_time = 0;
  for (int i = 0; i < num_processes; i++) {
    total_waiting_time += schedule[i] - processes[i].burst_time;
  }
  return total_waiting_time / num_processes;
}

int main() {
  Process processes[] = {
    {1, 10, 0},
    {2, 5, 2},
    {3, 8, 4},
    {4, 7, 6},
    {5, 3, 10},
    {6, 4, 12},
    {7, 9, 15},
    {8, 10, 18}
  };
  int num_processes = sizeof(processes) / sizeof(Process);

  int schedule[num_processes];
  for (int i = 0; i < num_processes; i++) {
    schedule[i] = processes[i].burst_time;
  }

  print_processes(processes, num_processes);
  print_schedule(processes, num_processes, schedule);
  printf("Total burst time: %d\n", calculate_total_burst_time(processes, num_processes, schedule));
  printf("Total turnaround time: %d\n", calculate_total_turnaround_time(processes, num_processes, schedule));
  printf("Average turnaround time: %d\n", calculate_average_turnaround_time(processes, num_processes, schedule));
  printf("Average waiting time: %d\n", calculate_average_waiting_time(processes, num_processes, schedule));

  return 0;
}