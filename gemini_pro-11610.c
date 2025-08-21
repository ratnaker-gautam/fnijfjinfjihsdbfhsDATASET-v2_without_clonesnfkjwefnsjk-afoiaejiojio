//GEMINI-pro DATASET v1.0 Category: Task Scheduler ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <signal.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

// Define the number of tasks to be scheduled
#define NUM_TASKS 10

// Define the maximum running time for each task in seconds
#define MAX_RUNNING_TIME 10

// Define the time quantum for each task in seconds
#define TIME_QUANTUM 1

// Define the penalty for tasks that exceed their time quantum
#define PENALTY_FOR_EXCEEDING_TIME_QUANTUM 1

// Define the priority of each task
#define PRIORITY_LOW 0
#define PRIORITY_MEDIUM 1
#define PRIORITY_HIGH 2

// Define the states of each task
#define STATE_NEW 0
#define STATE_READY 1
#define STATE_RUNNING 2
#define STATE_TERMINATED 3

// Define the structure of each task
typedef struct task {
  int id;
  int priority;
  int state;
  int running_time;
  int remaining_time;
} task;

// Define the global variables
task tasks[NUM_TASKS];
int current_time = 0;
int running_task_id = -1;

// Define the function to initialize the tasks
void init_tasks() {
  for (int i = 0; i < NUM_TASKS; i++) {
    tasks[i].id = i;
    tasks[i].priority = rand() % 3;
    tasks[i].state = STATE_NEW;
    tasks[i].running_time = rand() % MAX_RUNNING_TIME + 1;
    tasks[i].remaining_time = tasks[i].running_time;
  }
}

// Define the function to schedule the tasks
void schedule_tasks() {
  while (1) {
    // Check if there are any new tasks
    for (int i = 0; i < NUM_TASKS; i++) {
      if (tasks[i].state == STATE_NEW) {
        tasks[i].state = STATE_READY;
      }
    }

    // Find the highest priority task that is ready to run
    int highest_priority_task_id = -1;
    for (int i = 0; i < NUM_TASKS; i++) {
      if (tasks[i].state == STATE_READY && (highest_priority_task_id == -1 || tasks[i].priority > tasks[highest_priority_task_id].priority)) {
        highest_priority_task_id = i;
      }
    }

    // If there is no task ready to run, then wait for one second
    if (highest_priority_task_id == -1) {
      sleep(1);
      continue;
    }

    // Run the highest priority task for one time quantum
    running_task_id = highest_priority_task_id;
    tasks[running_task_id].state = STATE_RUNNING;
    tasks[running_task_id].remaining_time--;
    current_time++;

    // Check if the task has exceeded its time quantum
    if (tasks[running_task_id].remaining_time == 0) {
      tasks[running_task_id].state = STATE_READY;
      tasks[running_task_id].remaining_time = tasks[running_task_id].running_time;
      tasks[running_task_id].priority -= PENALTY_FOR_EXCEEDING_TIME_QUANTUM;
    }

    // Check if the task has terminated
    if (tasks[running_task_id].remaining_time == 0) {
      tasks[running_task_id].state = STATE_TERMINATED;
      running_task_id = -1;
    }
  }
}

// Define the function to print the status of the tasks
void print_tasks() {
  printf("Current time: %d\n", current_time);
  for (int i = 0; i < NUM_TASKS; i++) {
    printf("Task %d: state = %d, priority = %d, remaining time = %d\n", tasks[i].id, tasks[i].state, tasks[i].priority, tasks[i].remaining_time);
  }
}

// Define the main function
int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Initialize the tasks
  init_tasks();

  // Schedule the tasks
  schedule_tasks();

  // Print the status of the tasks
  print_tasks();

  return 0;
}