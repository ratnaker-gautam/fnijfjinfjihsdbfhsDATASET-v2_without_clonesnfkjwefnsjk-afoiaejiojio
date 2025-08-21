//Gemma-7B DATASET v1.0 Category: Task Scheduler ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define MAX_SCHEDULE 10

typedef struct Task {
  char name[20];
  int priority;
  int start_time;
  int duration;
} Task;

Task tasks[MAX_SCHEDULE];

void schedule_task(Task task) {
  int i;
  for (i = 0; i < MAX_SCHEDULE; i++) {
    if (tasks[i].name[0] == '\0') {
      tasks[i] = task;
      return;
    }
  }

  printf("Error: schedule_task() failed.\n");
  exit(1);
}

void execute_schedule() {
  int i;
  for (i = 0; i < MAX_SCHEDULE; i++) {
    if (tasks[i].name[0] != '\0' && tasks[i].start_time <= time(NULL)) {
      printf("Executing task: %s\n", tasks[i].name);
      sleep(tasks[i].duration);
    }
  }
}

int main() {
  Task task1 = {"Task 1", 1, 10, 5};
  Task task2 = {"Task 2", 2, 20, 3};
  Task task3 = {"Task 3", 3, 30, 2};

  schedule_task(task1);
  schedule_task(task2);
  schedule_task(task3);

  execute_schedule();

  return 0;
}