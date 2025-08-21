//GPT-4o-mini DATASET v1.0 Category: Task Scheduler ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <time.h>

#define MAX_TASKS 10
#define TASK_NAME_LEN 20

typedef struct {
    char name[TASK_NAME_LEN];
    int interval; // in seconds
    int duration; // in seconds (how long the task should run)
} Task;

typedef struct {
    Task tasks[MAX_TASKS];
    int taskCount;
    pthread_mutex_t lock;
} TaskScheduler;

void* taskRoutine(void* arg) {
    Task* task = (Task*)arg;
    
    printf("Task [%s] started, will run for %d seconds at an interval of %d seconds.\n", task->name, task->duration, task->interval);
    
    // Simulate the task doing some work
    sleep(task->duration);
    
    printf("Task [%s] finished.\n", task->name);
    return NULL;
}

void* schedulerRoutine(void* arg) {
    TaskScheduler* scheduler = (TaskScheduler*)arg;
    
    while (1) {
        for (int i = 0; i < scheduler->taskCount; i++) {
            pthread_mutex_lock(&scheduler->lock);
            Task* currentTask = &scheduler->tasks[i];
            printf("Scheduler: Checking task [%s] with interval [%d s]\n", currentTask->name, currentTask->interval);
            // Start a new thread for each task
            pthread_t taskThread;
            pthread_create(&taskThread, NULL, taskRoutine, (void*)currentTask);
            pthread_detach(taskThread); // Detach it so we do not need to join the thread
            pthread_mutex_unlock(&scheduler->lock);
            sleep(currentTask->interval);
        }
    }
    return NULL;
}

void addTask(TaskScheduler* scheduler, const char* name, int interval, int duration) {
    if (scheduler->taskCount < MAX_TASKS) {
        pthread_mutex_lock(&scheduler->lock);
        Task newTask;
        snprintf(newTask.name, TASK_NAME_LEN, "%s", name);
        newTask.interval = interval;
        newTask.duration = duration;
        scheduler->tasks[scheduler->taskCount++] = newTask;
        pthread_mutex_unlock(&scheduler->lock);
        printf("Added task [%s] with interval [%d s] and duration [%d s].\n", name, interval, duration);
    } else {
        printf("Cannot add more tasks, maximum task limit reached.\n");
    }
}

int main() {
    TaskScheduler scheduler;
    scheduler.taskCount = 0;
    pthread_mutex_init(&scheduler.lock, NULL);
    
    // Add some tasks to the scheduler
    addTask(&scheduler, "Task 1", 5, 2); // Run every 5 seconds, should run for 2 seconds
    addTask(&scheduler, "Task 2", 7, 3); // Run every 7 seconds, should run for 3 seconds
    addTask(&scheduler, "Task 3", 4, 1); // Run every 4 seconds, should run for 1 second
    
    // Start the scheduler thread
    pthread_t schedulerThread;
    pthread_create(&schedulerThread, NULL, schedulerRoutine, (void*)&scheduler);
    pthread_detach(schedulerThread);

    // Keep the main thread alive to let the scheduler run
    while (1) {
        sleep(1);
    }

    pthread_mutex_destroy(&scheduler.lock);
    return 0;
}