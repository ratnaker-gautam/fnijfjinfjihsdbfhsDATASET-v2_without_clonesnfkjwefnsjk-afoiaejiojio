//GPT-4o-mini DATASET v1.0 Category: Task Scheduler ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>
#include <string.h>
#include <unistd.h>

#define MAX_TASKS 10
#define TASK_NAME_LENGTH 50

typedef struct {
    char name[TASK_NAME_LENGTH];
    int delay; // delay in seconds
    void (*taskFunction)(void); 
} Task;

typedef struct {
    Task tasks[MAX_TASKS];
    int taskCount;
    pthread_mutex_t mutex;
} TaskScheduler;

void helloWorldTask() {
    printf("Hello World! Task Executed: %ld\n", time(NULL));
}

void currentTimeTask() {
    printf("Current Time: %ld\n", time(NULL));
}

void sampleTask() {
    printf("Sample Task Executed: %ld\n", time(NULL));
}

void addTask(TaskScheduler *scheduler, const char *name, int delay, void (*taskFunction)(void)) {
    pthread_mutex_lock(&(scheduler->mutex));
    
    if (scheduler->taskCount < MAX_TASKS) {
        strcpy(scheduler->tasks[scheduler->taskCount].name, name);
        scheduler->tasks[scheduler->taskCount].delay = delay;
        scheduler->tasks[scheduler->taskCount].taskFunction = taskFunction;
        scheduler->taskCount++;
        printf("Task \"%s\" added with a delay of %d seconds.\n", name, delay);
    } else {
        printf("Maximum task limit reached. Cannot add new task \"%s\".\n", name);
    }
    
    pthread_mutex_unlock(&(scheduler->mutex));
}

void *executeTasks(void *arg) {
    TaskScheduler *scheduler = (TaskScheduler *)arg;

    while (1) {
        for (int i = 0; i < scheduler->taskCount; i++) {
            sleep(scheduler->tasks[i].delay); // Wait for the specified delay
            pthread_mutex_lock(&(scheduler->mutex));
            if (scheduler->tasks[i].taskFunction != NULL) {
                printf("Executing Task: %s\n", scheduler->tasks[i].name);
                scheduler->tasks[i].taskFunction(); // Execute the task
            }
            pthread_mutex_unlock(&(scheduler->mutex));
        }
    }
    return NULL;
}

int main() {
    TaskScheduler scheduler;
    scheduler.taskCount = 0;
    pthread_mutex_init(&(scheduler.mutex), NULL);

    // Adding tasks to scheduler
    addTask(&scheduler, "Hello World", 5, helloWorldTask);
    addTask(&scheduler, "Current Time", 3, currentTimeTask);
    addTask(&scheduler, "Sample Task", 7, sampleTask);

    // Create a thread to execute tasks
    pthread_t taskThread;
    if (pthread_create(&taskThread, NULL, executeTasks, (void *)&scheduler) != 0) {
        perror("Failed to create task execution thread");
        return 1;
    }

    // Simulate scheduler running
    // Let it run for 30 seconds before exiting (for demonstration purposes)
    sleep(30);

    // Cleanup
    pthread_cancel(taskThread);
    pthread_join(taskThread, NULL);
    pthread_mutex_destroy(&(scheduler.mutex));
  
    printf("Task Scheduler terminated.\n");
    return 0;
}