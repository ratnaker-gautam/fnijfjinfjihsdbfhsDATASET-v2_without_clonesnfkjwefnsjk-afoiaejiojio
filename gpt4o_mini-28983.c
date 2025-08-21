//GPT-4o-mini DATASET v1.0 Category: Task Scheduler ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <time.h>
#include <string.h>

#define MAX_TASKS 10
#define NAME_LENGTH 50

typedef struct {
    char name[NAME_LENGTH];
    int interval; // in seconds
    int repetitions;
    void (*task_func)(const char*);
} Task;

Task tasks[MAX_TASKS];
int task_count = 0;
pthread_mutex_t task_mutex;

void sample_task(const char* name) {
    printf("Task: %s is executing at %ld\n", name, time(NULL));
}

void* run_task(void* arg) {
    Task* task = (Task*)arg;
    for (int i = 0; i < task->repetitions; i++) {
        sleep(task->interval);
        task->task_func(task->name);
    }
    return NULL;
}

void add_task(const char* name, int interval, int repetitions, void (*task_func)(const char*)) {
    pthread_mutex_lock(&task_mutex);
    if (task_count < MAX_TASKS) {
        strncpy(tasks[task_count].name, name, NAME_LENGTH);
        tasks[task_count].interval = interval;
        tasks[task_count].repetitions = repetitions;
        tasks[task_count].task_func = task_func;
        task_count++;
    } else {
        printf("Maximum task limit reached.\n");
    }
    pthread_mutex_unlock(&task_mutex);
}

void start_tasks() {
    pthread_t threads[MAX_TASKS];
    for (int i = 0; i < task_count; i++) {
        pthread_create(&threads[i], NULL, run_task, (void*)&tasks[i]);
    }
    for (int i = 0; i < task_count; i++) {
        pthread_join(threads[i], NULL);
    }
}

int main() {
    // Mutex initialization
    if (pthread_mutex_init(&task_mutex, NULL) != 0) {
        printf("Mutex init failed\n");
        return 1;
    }

    // Adding tasks
    add_task("Task 1", 2, 5, sample_task); // Runs every 2 seconds, 5 times
    add_task("Task 2", 3, 3, sample_task); // Runs every 3 seconds, 3 times
    add_task("Task 3", 1, 10, sample_task); // Runs every 1 second, 10 times

    // Start executing tasks
    start_tasks();

    // Clean up
    pthread_mutex_destroy(&task_mutex);
    return 0;
}