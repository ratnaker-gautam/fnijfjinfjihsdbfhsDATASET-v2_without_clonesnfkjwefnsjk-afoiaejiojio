//GEMINI-pro DATASET v1.0 Category: System boot optimizer ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define NO_OF_PROCS 50
#define MAX_STR_LEN 256

// Structure to store process details
typedef struct {
  char name[MAX_STR_LEN];  // Process name
  int arrival_time;         // Process arrival time
  int burst_time;           // Process burst time
  int priority;             // Process priority
  int turnaround_time;      // Process turnaround time
  int waiting_time;         // Process waiting time
} Process;

// Function to initialize the process details
void init_processes(Process *processes, int no_of_procs) {
  for (int i = 0; i < no_of_procs; i++) {
    char name[MAX_STR_LEN];
    sprintf(name, "Process-%d", i + 1);
    strcpy(processes[i].name, name);
    processes[i].arrival_time = (i + 1) * 10;
    processes[i].burst_time = (i + 1) * 5;
    processes[i].priority = (i + 1) * 2;
    processes[i].turnaround_time = 0;
    processes[i].waiting_time = 0;
  }
}

// Function to compare two processes based on their priority
int compare_processes(const void *a, const void *b) {
  Process *p1 = (Process *)a;
  Process *p2 = (Process *)b;
  return p1->priority - p2->priority;
}

// Function to calculate the turnaround time and waiting time for each process
void calculate_times(Process *processes, int no_of_procs) {
  // Sort the processes based on their priority
  qsort(processes, no_of_procs, sizeof(Process), compare_processes);

  // Calculate the turnaround time and waiting time for each process
  int current_time = 0;
  for (int i = 0; i < no_of_procs; i++) {
    processes[i].turnaround_time = current_time + processes[i].burst_time;
    processes[i].waiting_time = processes[i].turnaround_time - processes[i].burst_time;
    current_time += processes[i].burst_time;
  }
}

// Function to print the process details
void print_processes(Process *processes, int no_of_procs) {
  printf("\nProcess Details:\n");
  printf("%-20s%-15s%-15s%-15s%-15s%-15s\n", "Process Name", "Arrival Time", "Burst Time", "Priority", "Turnaround Time", "Waiting Time");
  for (int i = 0; i < no_of_procs; i++) {
    printf("%-20s%-15d%-15d%-15d%-15d%-15d\n", processes[i].name, processes[i].arrival_time, processes[i].burst_time, processes[i].priority, processes[i].turnaround_time, processes[i].waiting_time);
  }
}

// Main function
int main() {
  // Initialize the process details
  Process processes[NO_OF_PROCS];
  init_processes(processes, NO_OF_PROCS);

  // Calculate the turnaround time and waiting time for each process
  calculate_times(processes, NO_OF_PROCS);

  // Print the process details
  print_processes(processes, NO_OF_PROCS);

  return 0;
}