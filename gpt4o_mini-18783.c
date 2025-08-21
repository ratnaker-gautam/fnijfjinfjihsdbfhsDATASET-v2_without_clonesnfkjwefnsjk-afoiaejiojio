//GPT-4o-mini DATASET v1.0 Category: Task Scheduler ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>
#include <unistd.h>
#include <string.h>

#define MAX_TASKS 10
#define NAME_LENGTH 50
#define MAX_DURATION 20

typedef struct {
    char name[NAME_LENGTH];
    int duration;
    time_t scheduled_time;
    int (*task_func)(void);
} Task;

typedef struct {
    Task tasks[MAX_TASKS];
    int count;
    pthread_mutex_t lock;
} TaskScheduler;

int sample_task1(void) {
    printf("Executing Task 1: %s\n", "Sample Task 1");
    sleep(2);
    return 0;
}

int sample_task2(void) {
    printf("Executing Task 2: %s\n", "Sample Task 2");
    sleep(3);
    return 0;
}

int add_task(TaskScheduler *scheduler, const char *name, int duration, int (*task_func)(void)) {
    pthread_mutex_lock(&scheduler->lock);
    if (scheduler->count >= MAX_TASKS) {
        printf("Task Scheduler is full!\n");
        pthread_mutex_unlock(&scheduler->lock);
        return -1;
    }

    Task *new_task = &scheduler->tasks[scheduler->count++];
    strncpy(new_task->name, name, NAME_LENGTH);
    new_task->duration = duration;
    new_task->scheduled_time = time(NULL) + duration;
    new_task->task_func = task_func;

    printf("Added Task: %s scheduled in %d seconds.\n", name, duration);
    pthread_mutex_unlock(&scheduler->lock);
    return 0;
}

void execute_task(Task *task) {
    if (task->task_func != NULL) {
        task->task_func();
    } else {
        printf("No function assigned to task: %s\n", task->name);
    }
}

void *task_runner(void *arg) {
    TaskScheduler *scheduler = (TaskScheduler *)arg;

    while (1) {
        time_t current_time = time(NULL);
        pthread_mutex_lock(&scheduler->lock);

        for (int i = 0; i < scheduler->count; i++) {
            Task *task = &scheduler->tasks[i];
            if (task->scheduled_time <= current_time) {
                printf("Running Task: %s\n", task->name);
                execute_task(task);

                // Shift tasks left after execution
                for (int j = i; j < scheduler->count - 1; j++) {
                    scheduler->tasks[j] = scheduler->tasks[j + 1];
                }
                scheduler->count--;
                i--;  // Adjust index due to shifting
            }
        }
        pthread_mutex_unlock(&scheduler->lock);
        sleep(1);  // Sleep to prevent busy waiting
    }
    return NULL;
}

int main() {
    TaskScheduler scheduler = { .count = 0, .lock = PTHREAD_MUTEX_INITIALIZER };
    pthread_t runner_thread;

    // Initialize the scheduler thread
    pthread_create(&runner_thread, NULL, task_runner, (void *)&scheduler);

    // Adding tasks
    add_task(&scheduler, "Task 1", 5, sample_task1);
    add_task(&scheduler, "Task 2", 10, sample_task2);
    add_task(&scheduler, "Task 3", 2, sample_task1);
    add_task(&scheduler, "Task 4", 7, sample_task2);

    // Wait for thread to finish (in reality, it will run indefinitely)
    pthread_join(runner_thread, NULL);

    return 0;
}