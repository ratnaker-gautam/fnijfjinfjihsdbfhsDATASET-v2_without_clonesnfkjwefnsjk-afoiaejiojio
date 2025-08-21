//GEMINI-pro DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: safe
#include <stdio.h>
#include <stdlib.h>

// Process structure
typedef struct Process {
  int pid;        // Process ID
  int burst_time; // Burst time
  int arrival_time; // Arrival time
} Process;

// Function to compare processes by arrival time
int compare_arrival_time(const void *a, const void *b) {
  const Process *p1 = (const Process *)a;
  const Process *p2 = (const Process *)b;
  return p1->arrival_time - p2->arrival_time;
}

// Function to compare processes by burst time
int compare_burst_time(const void *a, const void *b) {
  const Process *p1 = (const Process *)a;
  const Process *p2 = (const Process *)b;
  return p1->burst_time - p2->burst_time;
}

// Function to perform Shortest Job First (SJF) scheduling
void sjf(Process processes[], int n) {
  // Sort processes by arrival time
  qsort(processes, n, sizeof(Process), compare_arrival_time);

  // Initialize variables
  int current_time = 0;
  int completed_processes = 0;
  int total_waiting_time = 0;
  int total_turnaround_time = 0;

  // Loop until all processes are completed
  while (completed_processes < n) {
    // Get the next eligible process
    int next_process = -1;
    for (int i = 0; i < n; i++) {
      if (processes[i].arrival_time <= current_time && processes[i].burst_time > 0) {
        if (next_process == -1 || processes[i].burst_time < processes[next_process].burst_time) {
          next_process = i;
        }
      }
    }

    // If there are no eligible processes, advance time
    if (next_process == -1) {
      current_time++;
      continue;
    }

    // Execute the process
    current_time += processes[next_process].burst_time;
    processes[next_process].burst_time = 0;
    completed_processes++;

    // Calculate waiting time and turnaround time
    int waiting_time = current_time - processes[next_process].arrival_time - processes[next_process].burst_time;
    int turnaround_time = current_time - processes[next_process].arrival_time;
    total_waiting_time += waiting_time;
    total_turnaround_time += turnaround_time;
  }

  // Calculate average waiting time and turnaround time
  float average_waiting_time = (float)total_waiting_time / n;
  float average_turnaround_time = (float)total_turnaround_time / n;

  // Print results
  printf("SJF Scheduling Algorithm:\n");
  printf("Average waiting time: %.2f\n", average_waiting_time);
  printf("Average turnaround time: %.2f\n", average_turnaround_time);
}

// Function to perform First Come First Served (FCFS) scheduling
void fcfs(Process processes[], int n) {
  // Sort processes by arrival time
  qsort(processes, n, sizeof(Process), compare_arrival_time);

  // Initialize variables
  int current_time = 0;
  int completed_processes = 0;
  int total_waiting_time = 0;
  int total_turnaround_time = 0;

  // Loop until all processes are completed
  while (completed_processes < n) {
    // Get the next eligible process
    int next_process = -1;
    for (int i = 0; i < n; i++) {
      if (processes[i].arrival_time <= current_time && processes[i].burst_time > 0) {
        next_process = i;
        break;
      }
    }

    // If there are no eligible processes, advance time
    if (next_process == -1) {
      current_time++;
      continue;
    }

    // Execute the process
    current_time += processes[next_process].burst_time;
    processes[next_process].burst_time = 0;
    completed_processes++;

    // Calculate waiting time and turnaround time
    int waiting_time = current_time - processes[next_process].arrival_time - processes[next_process].burst_time;
    int turnaround_time = current_time - processes[next_process].arrival_time;
    total_waiting_time += waiting_time;
    total_turnaround_time += turnaround_time;
  }

  // Calculate average waiting time and turnaround time
  float average_waiting_time = (float)total_waiting_time / n;
  float average_turnaround_time = (float)total_turnaround_time / n;

  // Print results
  printf("FCFS Scheduling Algorithm:\n");
  printf("Average waiting time: %.2f\n", average_waiting_time);
  printf("Average turnaround time: %.2f\n", average_turnaround_time);
}

// Function to perform Round Robin (RR) scheduling
void rr(Process processes[], int n, int quantum) {
  // Sort processes by arrival time
  qsort(processes, n, sizeof(Process), compare_arrival_time);

  // Initialize variables
  int current_time = 0;
  int completed_processes = 0;
  int total_waiting_time = 0;
  int total_turnaround_time = 0;

  // Create a queue to store processes
  int queue[n];
  int head = 0;
  int tail = 0;

  // Loop until all processes are completed
  while (completed_processes < n) {
    // Get the next eligible process
    int next_process = -1;
    for (int i = head; i < tail; i++) {
      if (processes[queue[i]].burst_time > 0) {
        next_process = queue[i];
        break;
      }
    }

    // If there are no eligible processes, advance time
    if (next_process == -1) {
      current_time++;
      continue;
    }

    // Execute the process for the given quantum
    int time_slice = quantum;
    if (processes[next_process].burst_time < quantum) {
      time_slice = processes[next_process].burst_time;
    }
    current_time += time_slice;
    processes[next_process].burst_time -= time_slice;

    // If the process has finished, remove it from the queue
    if (processes[next_process].burst_time == 0) {
      head++;
      completed_processes++;
    } else {
      tail++;
      queue[tail] = next_process;
    }

    // Calculate waiting time and turnaround time
    int waiting_time = current_time - processes[next_process].arrival_time - processes[next_process].burst_time;
    int turnaround_time = current_time - processes[next_process].arrival_time;
    total_waiting_time += waiting_time;
    total_turnaround_time += turnaround_time;
  }

  // Calculate average waiting time and turnaround time
  float average_waiting_time = (float)total_waiting_time / n;
  float average_turnaround_time = (float)total_turnaround_time / n;

  // Print results
  printf("RR Scheduling Algorithm (Quantum: %d):\n", quantum);
  printf("Average waiting time: %.2f\n", average_waiting_time);
  printf("Average turnaround time: %.2f\n", average_turnaround_time);
}

int main() {
  // Create an array of processes
  Process processes[] = {
      {1, 5, 0},
      {2, 3, 1},
      {3, 2, 2},
      {4, 4, 3},
      {5, 1, 4},
  };
  int n = sizeof(processes) / sizeof(processes[0]);

  // Perform SJF scheduling
  sjf(processes, n);

  // Perform FCFS scheduling
  fcfs(processes, n);

  // Perform RR scheduling with a quantum of 2
  rr(processes, n, 2);

  return 0;
}