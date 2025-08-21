//GPT-4o-mini DATASET v1.0 Category: Task Scheduler ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <time.h>
#include <string.h>

#define MAX_TASKS 10
#define TASK_NAME_LENGTH 20

typedef struct {
    char name[TASK_NAME_LENGTH];
    int interval; // in seconds
    int duration; // in seconds
} Task;

typedef struct {
    Task tasks[MAX_TASKS];
    int task_count;
    pthread_t threads[MAX_TASKS];
} TaskScheduler;

void *execute_task(void *arg) {
    Task *task = (Task *)arg;
    printf("Task '%s' started, will run for %d seconds and execute every %d seconds.\n", 
            task->name, task->duration, task->interval);

    while (1) {
        time_t start_time = time(NULL);
        
        // Simulating task execution
        printf("Task '%s' is running...\n", task->name);
        sleep(task->duration);
        
        // Time is up, check if we continue or stop
        time_t elapsed_time = time(NULL) - start_time;
        printf("Task '%s' completed in %lu seconds, waiting %d seconds before next execution...\n",
                task->name, elapsed_time, task->interval);
        sleep(task->interval);
    }

    return NULL;
}

void add_task(TaskScheduler *scheduler, const char *name, int interval, int duration) {
    if (scheduler->task_count >= MAX_TASKS) {
        printf("Cannot add more tasks. Maximum limit reached.\n");
        return;
    }
    
    strncpy(scheduler->tasks[scheduler->task_count].name, name, TASK_NAME_LENGTH);
    scheduler->tasks[scheduler->task_count].interval = interval;
    scheduler->tasks[scheduler->task_count].duration = duration;

    pthread_create(&scheduler->threads[scheduler->task_count], NULL, execute_task, 
                   (void *)&scheduler->tasks[scheduler->task_count]);
    scheduler->task_count++;
}

void wait_for_tasks(TaskScheduler *scheduler) {
    for (int i = 0; i < scheduler->task_count; i++) {
        pthread_join(scheduler->threads[i], NULL);
    }
}

int main() {
    TaskScheduler scheduler;
    scheduler.task_count = 0;

    add_task(&scheduler, "Task1", 10, 2);
    add_task(&scheduler, "Task2", 5, 3);
    add_task(&scheduler, "Task3", 7, 1);

    printf("Starting task scheduler...\n");
    wait_for_tasks(&scheduler);

    return 0;
}