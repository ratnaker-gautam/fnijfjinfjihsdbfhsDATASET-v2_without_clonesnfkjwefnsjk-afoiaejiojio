//GEMINI-pro DATASET v1.0 Category: Greedy Algorithms ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct process {
  int arrival_time;
  int burst_time;
  int remaining_time;
  int priority;
  int id;
} process;

int compare(const void *a, const void *b) {
  process *p1 = (process *)a;
  process *p2 = (process *)b;
  return p1->arrival_time - p2->arrival_time;
}

void display(process processes[], int size) {
  printf("\n====================================================================================\n");
  printf("Process | Arrival Time | Burst Time | Remaining Time | Priority | ID |\n");
  printf("====================================================================================\n");
  for (int i = 0; i < size; i++) {
    printf("P%d\t\t%d\t\t%d\t\t%d\t\t%d\t\t%d\n", processes[i].id, processes[i].arrival_time, processes[i].burst_time, processes[i].remaining_time, processes[i].priority, processes[i].id);
  }
  printf("====================================================================================\n");
}

void greedy(process processes[], int size) {
  // Sort the processes by arrival time
  qsort(processes, size, sizeof(process), compare);

  // Initialize the current time to 0
  int current_time = 0;

  // Initialize the queue of processes
  int queue_size = 0;
  process *queue[size];

  // While there are still processes to be executed
  while (queue_size > 0 || current_time < processes[size - 1].arrival_time) {
    // If the current time is greater than or equal to the arrival time of the next process
    if (current_time >= processes[queue_size].arrival_time) {
      // Add the process to the queue
      queue[queue_size] = &processes[queue_size];
      queue_size++;

      // Sort the queue by priority
      qsort(queue, queue_size, sizeof(process *), compare);
    }

    // If the queue is not empty
    if (queue_size > 0) {
      // Get the process with the highest priority
      process *process = queue[0];

      // Execute the process for one time unit
      process->remaining_time--;

      // If the process has finished executing
      if (process->remaining_time == 0) {
        // Remove the process from the queue
        for (int i = 0; i < queue_size; i++) {
          if (queue[i] == process) {
            for (int j = i; j < queue_size - 1; j++) {
              queue[j] = queue[j + 1];
            }
            queue_size--;
            break;
          }
        }
      }

      // Increment the current time
      current_time++;
    } else {
      // Increment the current time
      current_time++;
    }
  }

  // Display the final results
  display(processes, size);
}

int main() {
  // Initialize the processes
  process processes[] = {
    {0, 2, 2, 1, 1},
    {1, 3, 3, 2, 2},
    {2, 4, 4, 3, 3},
    {3, 5, 5, 4, 4},
    {4, 6, 6, 5, 5},
  };
  int size = sizeof(processes) / sizeof(processes[0]);

  // Display the initial state of the processes
  display(processes, size);

  // Compute the greedy schedule
  greedy(processes, size);

  return 0;
}