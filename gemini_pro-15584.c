//GEMINI-pro DATASET v1.0 Category: Task Scheduler ; Style: asynchronous
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct task {
  void (*func)(void *);
  void *arg;
  struct task *next;
} task_t;

typedef struct scheduler {
  struct task *head;
  struct task *tail;
  bool running;
} scheduler_t;

void scheduler_init(scheduler_t *scheduler) {
  scheduler->head = NULL;
  scheduler->tail = NULL;
  scheduler->running = false;
}

void scheduler_start(scheduler_t *scheduler) {
  scheduler->running = true;
  while (scheduler->running) {
    if (scheduler->head != NULL) {
      task_t *task = scheduler->head;
      scheduler->head = task->next;
      if (scheduler->head == NULL) {
        scheduler->tail = NULL;
      }
      task->func(task->arg);
      free(task);
    }
  }
}

void scheduler_stop(scheduler_t *scheduler) {
  scheduler->running = false;
}

void scheduler_add_task(scheduler_t *scheduler, void (*func)(void *), void *arg) {
  task_t *task = malloc(sizeof(task_t));
  if (task == NULL) {
    return;
  }
  task->func = func;
  task->arg = arg;
  task->next = NULL;
  if (scheduler->tail == NULL) {
    scheduler->head = task;
    scheduler->tail = task;
  } else {
    scheduler->tail->next = task;
    scheduler->tail = task;
  }
}

void print_task(void *arg) {
  char *message = (char *)arg;
  printf("%s\n", message);
}

int main() {
  scheduler_t scheduler;
  scheduler_init(&scheduler);

  scheduler_add_task(&scheduler, print_task, "Hello, world!");
  scheduler_add_task(&scheduler, print_task, "This is a task scheduler.");
  scheduler_add_task(&scheduler, print_task, "It's asynchronous.");

  scheduler_start(&scheduler);

  return 0;
}