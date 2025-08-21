//Gemma-7B DATASET v1.0 Category: Task Scheduler ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define MAX_TASKS 10

struct Task {
  char name[20];
  int priority;
  int state;
  void (*function)(void);
};

void task_scheduler(struct Task tasks[]) {
  int i, current_priority = 0, current_task = -1;
  while (1) {
    for (i = 0; i < MAX_TASKS; i++) {
      if (tasks[i].state == 0 && tasks[i].priority >= current_priority) {
        current_task = i;
      }
    }

    if (current_task != -1) {
      tasks[current_task].state = 1;
      printf("Executing task: %s\n", tasks[current_task].name);
      tasks[current_task].function();
      sleep(1);
      tasks[current_task].state = 0;
    } else {
      sleep(1);
    }
  }
}

void task_one(void) {
  printf("Task one is running\n");
}

void task_two(void) {
  printf("Task two is running\n");
}

void task_three(void) {
  printf("Task three is running\n");
}

int main() {
  struct Task tasks[MAX_TASKS] = {
    {"Task one", 1, 0, task_one},
    {"Task two", 2, 0, task_two},
    {"Task three", 3, 0, task_three}
  };

  task_scheduler(tasks);

  return 0;
}