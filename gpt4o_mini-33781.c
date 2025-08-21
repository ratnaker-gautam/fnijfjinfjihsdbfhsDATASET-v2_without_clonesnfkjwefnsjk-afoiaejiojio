//GPT-4o-mini DATASET v1.0 Category: Task Scheduler ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>
#include <pthread.h>

#define MAX_TASKS 10
#define TASK_NAME_LEN 50

typedef struct {
    char name[TASK_NAME_LEN];
    int interval; // in seconds
    int duration; // in seconds
    int execution_count;
} Task;

typedef struct {
    Task tasks[MAX_TASKS];
    int count;
    pthread_mutex_t lock;
} TaskScheduler;

void* execute_task(void* arg) {
    Task* task = (Task*)arg;
    while (task->execution_count > 0) {
        printf("Executing task: %s\n", task->name);
        sleep(task->duration);
        printf("Finished task: %s\n", task->name);
        task->execution_count--;
        sleep(task->interval); // Wait for the interval before next execution
    }
    return NULL;
}

void add_task(TaskScheduler* scheduler, const char* name, int interval, int duration, int execution_count) {
    pthread_mutex_lock(&scheduler->lock);
    if (scheduler->count < MAX_TASKS) {
        Task* new_task = &scheduler->tasks[scheduler->count++];
        strncpy(new_task->name, name, TASK_NAME_LEN - 1);
        new_task->interval = interval;
        new_task->duration = duration;
        new_task->execution_count = execution_count;
        printf("Added task: %s with interval %d, duration %d, execution count %d\n", name, interval, duration, execution_count);
    } else {
        printf("Task scheduler is full! Cannot add more tasks.\n");
    }
    pthread_mutex_unlock(&scheduler->lock);
}

void start_scheduler(TaskScheduler* scheduler) {
    pthread_t threads[MAX_TASKS];
    for (int i = 0; i < scheduler->count; i++) {
        pthread_create(&threads[i], NULL, execute_task, (void*)&scheduler->tasks[i]);
    }
    for (int i = 0; i < scheduler->count; i++) {
        pthread_join(threads[i], NULL);
    }
}

int main() {
    TaskScheduler scheduler = {.count = 0};
    pthread_mutex_init(&scheduler.lock, NULL);

    add_task(&scheduler, "Task 1", 3, 1, 5); // Execute every 3 seconds, takes 1 second, run 5 times
    add_task(&scheduler, "Task 2", 4, 2, 3); // Execute every 4 seconds, takes 2 seconds, run 3 times
    add_task(&scheduler, "Task 3", 5, 1, 2); // Execute every 5 seconds, takes 1 second, run 2 times

    printf("Starting scheduler...\n");
    start_scheduler(&scheduler);

    pthread_mutex_destroy(&scheduler.lock);
    return 0;
}