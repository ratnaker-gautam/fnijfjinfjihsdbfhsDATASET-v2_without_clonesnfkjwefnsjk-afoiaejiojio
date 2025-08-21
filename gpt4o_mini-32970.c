//GPT-4o-mini DATASET v1.0 Category: Task Scheduler ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <stdbool.h>
#include <string.h>
#include <time.h>

#define MAX_TASKS 10
#define TASK_NAME_LENGTH 50
#define SLEEP_TIME 1

typedef struct {
    char name[TASK_NAME_LENGTH];
    int interval; // Interval in seconds
    int nextExecution; // When to execute the task next
    void (*taskFunction)(const char *);
} Task;

typedef struct {
    Task tasks[MAX_TASKS];
    int taskCount;
    bool running;
    pthread_mutex_t lock;
} TaskScheduler;

// Function to simulate a task
void sampleTask(const char *taskName) {
    printf("Executing task: %s at %ld\n", taskName, time(NULL));
}

// Function to initialize the scheduler
void initScheduler(TaskScheduler *scheduler) {
    scheduler->taskCount = 0;
    scheduler->running = true;
    pthread_mutex_init(&scheduler->lock, NULL);
}

// Function to add a task to the scheduler
bool addTask(TaskScheduler *scheduler, const char *name, int interval, void (*taskFunction)(const char *)) {
    if (scheduler->taskCount >= MAX_TASKS) {
        printf("Maximum task limit reached. Cannot add new task: %s\n", name);
        return false;
    }
    pthread_mutex_lock(&scheduler->lock);
    strcpy(scheduler->tasks[scheduler->taskCount].name, name);
    scheduler->tasks[scheduler->taskCount].interval = interval;
    scheduler->tasks[scheduler->taskCount].nextExecution = time(NULL) + interval;
    scheduler->tasks[scheduler->taskCount].taskFunction = taskFunction;
    scheduler->taskCount++;
    pthread_mutex_unlock(&scheduler->lock);
    return true;
}

// Function to remove a task from the scheduler
bool removeTask(TaskScheduler *scheduler, const char *name) {
    pthread_mutex_lock(&scheduler->lock);
    for (int i = 0; i < scheduler->taskCount; i++) {
        if (strcmp(scheduler->tasks[i].name, name) == 0) {
            for (int j = i; j < scheduler->taskCount - 1; j++) {
                scheduler->tasks[j] = scheduler->tasks[j + 1];
            }
            scheduler->taskCount--;
            pthread_mutex_unlock(&scheduler->lock);
            return true;
        }
    }
    pthread_mutex_unlock(&scheduler->lock);
    printf("Task %s not found for removal.\n", name);
    return false;
}

// Task execution loop
void *runScheduler(void *arg) {
    TaskScheduler *scheduler = (TaskScheduler *)arg;

    while (scheduler->running) {
        time_t currentTime = time(NULL);
        pthread_mutex_lock(&scheduler->lock);
        for (int i = 0; i < scheduler->taskCount; i++) {
            Task *task = &scheduler->tasks[i];
            if (currentTime >= task->nextExecution) {
                task->taskFunction(task->name);
                task->nextExecution = currentTime + task->interval;
            }
        }
        pthread_mutex_unlock(&scheduler->lock);
        sleep(SLEEP_TIME);
    }
    return NULL;
}

// Function to stop the scheduler
void stopScheduler(TaskScheduler *scheduler) {
    pthread_mutex_lock(&scheduler->lock);
    scheduler->running = false;
    pthread_mutex_unlock(&scheduler->lock);
}

int main() {
    TaskScheduler scheduler;
    initScheduler(&scheduler);

    addTask(&scheduler, "Task1", 2, sampleTask);
    addTask(&scheduler, "Task2", 3, sampleTask);
    addTask(&scheduler, "Task3", 5, sampleTask);

    pthread_t schedulerThread;
    pthread_create(&schedulerThread, NULL, runScheduler, (void *)&scheduler);

    // Simulate the main application running for 20 seconds
    sleep(20);

    // Stop the scheduler and clean up
    stopScheduler(&scheduler);
    pthread_join(schedulerThread, NULL);
    pthread_mutex_destroy(&scheduler.lock);

    return 0;
}