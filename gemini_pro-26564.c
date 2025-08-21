//GEMINI-pro DATASET v1.0 Category: Task Scheduler ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define MAX_TASKS 100
#define MAX_NAME_LENGTH 32

typedef struct task {
  char name[MAX_NAME_LENGTH];
  int priority;
  int time;
  int running;
} task;

task tasks[MAX_TASKS];
int num_tasks = 0;

void add_task(char *name, int priority, int time) {
  if (num_tasks >= MAX_TASKS) {
    printf("Error: Too many tasks!\n");
    return;
  }

  strcpy(tasks[num_tasks].name, name);
  tasks[num_tasks].priority = priority;
  tasks[num_tasks].time = time;
  tasks[num_tasks].running = 0;

  num_tasks++;
}

void print_tasks() {
  for (int i = 0; i < num_tasks; i++) {
    printf("%s (%d, %d)\n", tasks[i].name, tasks[i].priority, tasks[i].time);
  }
}

void schedule_tasks() {
  while (num_tasks > 0) {
    int highest_priority = -1;
    int highest_index = -1;

    for (int i = 0; i < num_tasks; i++) {
      if (!tasks[i].running && tasks[i].priority > highest_priority) {
        highest_priority = tasks[i].priority;
        highest_index = i;
      }
    }

    if (highest_index == -1) {
      break;
    }

    tasks[highest_index].running = 1;
    tasks[highest_index].time--;

    if (tasks[highest_index].time == 0) {
      printf("%s completed!\n", tasks[highest_index].name);
      num_tasks--;
    }
  }
}

int main() {
  add_task("Task A", 10, 5);
  add_task("Task B", 5, 3);
  add_task("Task C", 15, 8);
  add_task("Task D", 7, 2);

  print_tasks();

  schedule_tasks();

  return 0;
}