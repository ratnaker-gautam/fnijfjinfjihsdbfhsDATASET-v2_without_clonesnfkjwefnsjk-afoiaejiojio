//GPT-4o-mini DATASET v1.0 Category: Task Scheduler ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <pthread.h>

#define MAX_TASKS 10
#define TASK_NAME_LENGTH 50
#define RUNNING 1
#define NOT_RUNNING 0

typedef struct {
    char name[TASK_NAME_LENGTH];
    int priority;
    int status;
} Task;

typedef struct {
    Task tasks[MAX_TASKS];
    int taskCount;
    pthread_mutex_t lock;
} TaskScheduler;

TaskScheduler scheduler;

void initScheduler(TaskScheduler *scheduler) {
    scheduler->taskCount = 0;
    pthread_mutex_init(&scheduler->lock, NULL);
}

int addTask(TaskScheduler *scheduler, const char* name, int priority) {
    if (scheduler->taskCount >= MAX_TASKS) {
        fprintf(stderr, "Paranoia Alert: Task limit reached!\n");
        return -1; // Task limit reached
    }
    
    pthread_mutex_lock(&scheduler->lock);
    strncpy(scheduler->tasks[scheduler->taskCount].name, name, TASK_NAME_LENGTH);
    scheduler->tasks[scheduler->taskCount].priority = priority;
    scheduler->tasks[scheduler->taskCount].status = NOT_RUNNING;
    scheduler->taskCount++;
    pthread_mutex_unlock(&scheduler->lock);
    
    printf("Task added: %s with priority %d\n", name, priority);
    return 0;
}

void *runTask(void *arg) {
    Task *task = (Task *)arg;
    
    // Check task integrity
    if (task->status == RUNNING) {
        fprintf(stderr, "Paranoia Alert: Task %s is already running!\n", task->name);
        return NULL;
    }

    printf("Starting task: %s\n", task->name);
    task->status = RUNNING;

    // Emulating task duration 
    sleep(rand() % 3 + 1); // Random time between 1 to 3 seconds

    task->status = NOT_RUNNING;
    printf("Finished task: %s\n", task->name);
    return NULL;
}

void executeTasks(TaskScheduler *scheduler) {
    pthread_t threads[MAX_TASKS];

    for (int i = 0; i < scheduler->taskCount; i++) {
        if (scheduler->tasks[i].status == NOT_RUNNING) {
            if (pthread_create(&threads[i], NULL, runTask, (void *)&scheduler->tasks[i]) != 0) {
                fprintf(stderr, "Paranoia Alert: Failed to create thread for task %s!\n", scheduler->tasks[i].name);
            }
        } else {
            fprintf(stderr, "Paranoia Alert: Task %s is in an invalid state!\n", scheduler->tasks[i].name);
        }
    }

    // Wait for all threads to finish
    for (int i = 0; i < scheduler->taskCount; i++) {
        if (scheduler->tasks[i].status == RUNNING) {
            pthread_join(threads[i], NULL);
        }
    }

    printf("All tasks executed. Current task state check....\n");
    for (int i = 0; i < scheduler->taskCount; i++) {
        printf("Task %s status: %s\n", scheduler->tasks[i].name, 
            (scheduler->tasks[i].status == RUNNING) ? "RUNNING" : "NOT RUNNING");
    }
}

int main() {
    srand(time(NULL));
    initScheduler(&scheduler);

    // Initialize tasks (some paranoia here as well)
    addTask(&scheduler, "Data Backup", 1);
    addTask(&scheduler, "File Cleanup", 2);
    addTask(&scheduler, "Transaction Log", 1);
    addTask(&scheduler, "System Scan", 3);
    
    // Execute tasks
    executeTasks(&scheduler);

    pthread_mutex_destroy(&scheduler.lock);
    return 0;
}