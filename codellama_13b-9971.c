//Code Llama-13B DATASET v1.0 Category: Task Scheduler ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <signal.h>
#include <unistd.h>
#include <sys/wait.h>

#define MAX_TASKS 100

typedef struct {
  int id;
  int time;
  int priority;
  int status;
} Task;

Task tasks[MAX_TASKS];
int num_tasks = 0;

int get_next_task() {
  int next_task = -1;
  for (int i = 0; i < num_tasks; i++) {
    if (tasks[i].status == 0) {
      next_task = i;
      break;
    }
  }
  return next_task;
}

void run_task(int task_id) {
  // Run the task
  printf("Running task %d\n", task_id);

  // Update the task status
  tasks[task_id].status = 1;

  // Wait for the task to complete
  sleep(tasks[task_id].time);

  // Update the task status
  tasks[task_id].status = 2;
}

void task_handler(int sig) {
  int task_id = get_next_task();
  if (task_id != -1) {
    run_task(task_id);
  } else {
    printf("No tasks to run\n");
  }
}

int main() {
  // Set up signal handler for SIGUSR1
  struct sigaction sa;
  sa.sa_handler = task_handler;
  sigemptyset(&sa.sa_mask);
  sa.sa_flags = 0;
  sigaction(SIGUSR1, &sa, NULL);

  // Set up tasks
  tasks[0].id = 0;
  tasks[0].time = 5;
  tasks[0].priority = 1;
  tasks[0].status = 0;
  num_tasks++;

  tasks[1].id = 1;
  tasks[1].time = 10;
  tasks[1].priority = 2;
  tasks[1].status = 0;
  num_tasks++;

  tasks[2].id = 2;
  tasks[2].time = 15;
  tasks[2].priority = 3;
  tasks[2].status = 0;
  num_tasks++;

  // Run the tasks
  while (num_tasks > 0) {
    kill(getpid(), SIGUSR1);
    wait(NULL);
  }

  return 0;
}