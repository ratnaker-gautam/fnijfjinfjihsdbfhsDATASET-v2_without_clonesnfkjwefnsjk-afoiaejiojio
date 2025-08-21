//Code Llama-13B DATASET v1.0 Category: Task Scheduler ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define MAX_TASKS 100

typedef struct {
  int id;
  int delay;
  void (*func)(void);
} Task;

Task tasks[MAX_TASKS];
int num_tasks = 0;

void add_task(int id, int delay, void (*func)(void)) {
  if (num_tasks >= MAX_TASKS) {
    printf("Maximum number of tasks reached!\n");
    return;
  }
  tasks[num_tasks].id = id;
  tasks[num_tasks].delay = delay;
  tasks[num_tasks].func = func;
  num_tasks++;
}

void schedule_task(int id) {
  for (int i = 0; i < num_tasks; i++) {
    if (tasks[i].id == id) {
      tasks[i].func();
      break;
    }
  }
}

void task1(void) {
  printf("Task 1 executed!\n");
}

void task2(void) {
  printf("Task 2 executed!\n");
}

void task3(void) {
  printf("Task 3 executed!\n");
}

int main(void) {
  add_task(1, 1000, task1);
  add_task(2, 2000, task2);
  add_task(3, 3000, task3);
  while (1) {
    schedule_task(1);
    schedule_task(2);
    schedule_task(3);
    sleep(1);
  }
  return 0;
}