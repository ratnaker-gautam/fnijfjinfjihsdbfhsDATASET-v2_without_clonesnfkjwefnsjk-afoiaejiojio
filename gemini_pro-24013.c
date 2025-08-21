//GEMINI-pro DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to represent a process
typedef struct Process
{
  int pid;            // Process ID
  int arrival_time;  // Arrival time
  int burst_time;  // Burst time
  int priority;      // Priority
  int remaining_time;  // Remaining time
  int waiting_time;  // Waiting time
  int turnaround_time;  // Turnaround time
} Process;

// Function to compare processes by arrival time
int compare_arrival_time(const void *a, const void *b)
{
  const Process *p1 = (const Process *)a;
  const Process *p2 = (const Process *)b;

  return p1->arrival_time - p2->arrival_time;
}

// Function to compare processes by priority
int compare_priority(const void *a, const void *b)
{
  const Process *p1 = (const Process *)a;
  const Process *p2 = (const Process *)b;

  return p1->priority - p2->priority;
}

// Function to calculate waiting time
void calculate_waiting_time(Process processes[], int n)
{
  processes[0].waiting_time = 0;

  for (int i = 1; i < n; i++)
  {
    processes[i].waiting_time = processes[i - 1].waiting_time + processes[i - 1].burst_time;
  }
}

// Function to calculate turnaround time
void calculate_turnaround_time(Process processes[], int n)
{
  for (int i = 0; i < n; i++)
  {
    processes[i].turnaround_time = processes[i].waiting_time + processes[i].burst_time;
  }
}

// Function to print the schedule
void print_schedule(Process processes[], int n)
{
  printf("Gantt Chart:\n");

  for (int i = 0; i < n; i++)
  {
    printf("| P%d | ", processes[i].pid);
  }

  printf("\n");

  for (int i = 0; i < n; i++)
  {
    printf("===========");
  }

  printf("\n");

  int start_time = 0;

  for (int i = 0; i < n; i++)
  {
    printf(" %d | ", start_time);
    start_time += processes[i].burst_time;
  }

  printf("\n");
}

// Function to print the statistics
void print_statistics(Process processes[], int n)
{
  float avg_waiting_time = 0;
  float avg_turnaround_time = 0;

  for (int i = 0; i < n; i++)
  {
    avg_waiting_time += processes[i].waiting_time;
    avg_turnaround_time += processes[i].turnaround_time;
  }

  avg_waiting_time /= n;
  avg_turnaround_time /= n;

  printf("Average waiting time: %.2f ms\n", avg_waiting_time);
  printf("Average turnaround time: %.2f ms\n", avg_turnaround_time);
}

// Main function
int main()
{
  // Create an array of processes
  Process processes[] = {
    {1, 0, 5, 1},
    {2, 2, 3, 2},
    {3, 4, 4, 3},
    {4, 6, 2, 4},
    {5, 8, 1, 5},
  };

  int n = sizeof(processes) / sizeof(processes[0]);

  // Sort the processes by arrival time
  qsort(processes, n, sizeof(Process), compare_arrival_time);

  // Calculate waiting time and turnaround time
  calculate_waiting_time(processes, n);
  calculate_turnaround_time(processes, n);

  // Print the schedule
  print_schedule(processes, n);

  // Print the statistics
  print_statistics(processes, n);

  return 0;
}