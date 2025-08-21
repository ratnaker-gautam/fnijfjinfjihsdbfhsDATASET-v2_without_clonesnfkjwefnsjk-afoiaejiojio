//GEMINI-pro DATASET v1.0 Category: Task Scheduler ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <unistd.h>
#include <pthread.h>
#include <time.h>

#define NUM_TASKS 5

typedef struct {
    int id;
    int priority;
    int execution_time;
} task_t;

typedef struct {
    pthread_mutex_t lock;
    pthread_cond_t cond;
    task_t *tasks[NUM_TASKS];
    int num_tasks;
    int current_task;
} scheduler_t;

scheduler_t scheduler;

void *task_thread(void *arg) {
    task_t *task = (task_t *)arg;

    // Acquire the lock
    pthread_mutex_lock(&scheduler.lock);

    // Wait until it's the task's turn to execute
    while (scheduler.current_task != task->id) {
        pthread_cond_wait(&scheduler.cond, &scheduler.lock);
    }

    // Execute the task
    printf("Task %d executing...\n", task->id);
    sleep(task->execution_time);

    // Release the lock
    pthread_mutex_unlock(&scheduler.lock);

    // Signal that the task is finished
    pthread_cond_signal(&scheduler.cond);

    return NULL;
}

int main() {
    // Initialize the scheduler
    pthread_mutex_init(&scheduler.lock, NULL);
    pthread_cond_init(&scheduler.cond, NULL);
    scheduler.num_tasks = 0;
    scheduler.current_task = -1;

    // Create the tasks
    task_t tasks[NUM_TASKS] = {
        { .id = 0, .priority = 1, .execution_time = 1 },
        { .id = 1, .priority = 2, .execution_time = 2 },
        { .id = 2, .priority = 3, .execution_time = 3 },
        { .id = 3, .priority = 4, .execution_time = 4 },
        { .id = 4, .priority = 5, .execution_time = 5 },
    };

    // Add the tasks to the scheduler
    for (int i = 0; i < NUM_TASKS; i++) {
        scheduler.tasks[i] = &tasks[i];
        scheduler.num_tasks++;
    }

    // Create the task threads
    pthread_t threads[NUM_TASKS];
    for (int i = 0; i < NUM_TASKS; i++) {
        pthread_create(&threads[i], NULL, task_thread, &tasks[i]);
    }

    // Wait for the task threads to finish
    for (int i = 0; i < NUM_TASKS; i++) {
        pthread_join(threads[i], NULL);
    }

    // Destroy the scheduler
    pthread_mutex_destroy(&scheduler.lock);
    pthread_cond_destroy(&scheduler.cond);

    return 0;
}