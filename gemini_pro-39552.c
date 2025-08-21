//GEMINI-pro DATASET v1.0 Category: Task Scheduler ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

typedef struct _task {
  void (*func)(void *arg);
  void *arg;
  struct _task *next;
} task;

typedef struct _scheduler {
  task *head;
  task *tail;
  pthread_mutex_t lock;
  pthread_cond_t cond;
} scheduler;

void scheduler_init(scheduler *s) {
  s->head = NULL;
  s->tail = NULL;
  pthread_mutex_init(&s->lock, NULL);
  pthread_cond_init(&s->cond, NULL);
}

void scheduler_destroy(scheduler *s) {
  task *t, *next;
  for (t = s->head; t != NULL; t = next) {
    next = t->next;
    free(t);
  }
  pthread_mutex_destroy(&s->lock);
  pthread_cond_destroy(&s->cond);
}

void scheduler_add(scheduler *s, void (*func)(void *arg), void *arg) {
  task *t = malloc(sizeof(task));
  t->func = func;
  t->arg = arg;
  t->next = NULL;
  pthread_mutex_lock(&s->lock);
  if (s->tail == NULL) {
    s->head = t;
  } else {
    s->tail->next = t;
  }
  s->tail = t;
  pthread_cond_signal(&s->cond);
  pthread_mutex_unlock(&s->lock);
}

void *scheduler_run(void *arg) {
  scheduler *s = arg;
  task *t;
  while (1) {
    pthread_mutex_lock(&s->lock);
    while (s->head == NULL) {
      pthread_cond_wait(&s->cond, &s->lock);
    }
    t = s->head;
    s->head = t->next;
    if (s->head == NULL) {
      s->tail = NULL;
    }
    pthread_mutex_unlock(&s->lock);
    t->func(t->arg);
    free(t);
  }
  return NULL;
}

void task1(void *arg) {
  printf("Task 1: %s\n", (char *)arg);
}

void task2(void *arg) {
  printf("Task 2: %d\n", *(int *)arg);
}

int main() {
  scheduler s;
  pthread_t tid;
  scheduler_init(&s);
  pthread_create(&tid, NULL, scheduler_run, &s);
  scheduler_add(&s, task1, "Hello from task 1");
  int arg2 = 100;
  scheduler_add(&s, task2, &arg2);
  scheduler_add(&s, task1, "Hello from task 1 again");
  pthread_join(tid, NULL);
  scheduler_destroy(&s);
  return 0;
}