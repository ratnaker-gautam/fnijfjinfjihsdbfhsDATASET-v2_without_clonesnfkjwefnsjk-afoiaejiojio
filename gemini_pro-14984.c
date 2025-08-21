//GEMINI-pro DATASET v1.0 Category: Task Scheduler ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <pthread.h>
#include <unistd.h>

#define MAX_TASKS 10

typedef struct task {
    void (*func)(void *);
    void *arg;
} task_t;

typedef struct task_queue {
    task_t tasks[MAX_TASKS];
    int head;
    int tail;
    pthread_mutex_t mutex;
    pthread_cond_t cond;
} task_queue_t;

task_queue_t task_queue;

void task_queue_init() {
    pthread_mutex_init(&task_queue.mutex, NULL);
    pthread_cond_init(&task_queue.cond, NULL);
    task_queue.head = 0;
    task_queue.tail = 0;
}

void task_queue_enqueue(task_t task) {
    pthread_mutex_lock(&task_queue.mutex);
    task_queue.tasks[task_queue.tail] = task;
    task_queue.tail = (task_queue.tail + 1) % MAX_TASKS;
    pthread_cond_signal(&task_queue.cond);
    pthread_mutex_unlock(&task_queue.mutex);
}

task_t task_queue_dequeue() {
    pthread_mutex_lock(&task_queue.mutex);
    while (task_queue.head == task_queue.tail) {
        pthread_cond_wait(&task_queue.cond, &task_queue.mutex);
    }
    task_t task = task_queue.tasks[task_queue.head];
    task_queue.head = (task_queue.head + 1) % MAX_TASKS;
    pthread_mutex_unlock(&task_queue.mutex);
    return task;
}

void task_function(void *arg) {
    printf("Task %d running\n", (int)arg);
    sleep(1);
}

void task_scheduler() {
    while (true) {
        task_t task = task_queue_dequeue();
        task.func(task.arg);
    }
}

int main() {
    task_queue_init();

    pthread_t scheduler_thread;
    pthread_create(&scheduler_thread, NULL, (void *)task_scheduler, NULL);

    for (int i = 0; i < 10; i++) {
        task_t task;
        task.func = task_function;
        task.arg = (void *)i;
        task_queue_enqueue(task);
    }

    pthread_join(scheduler_thread, NULL);

    return 0;
}