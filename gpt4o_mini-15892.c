//GPT-4o-mini DATASET v1.0 Category: Task Scheduler ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <time.h>
#include <string.h>

#define MAX_TASKS 10
#define TASK_NAME_LEN 50

typedef struct {
    char taskName[TASK_NAME_LEN];
    int interval; // in seconds
    int duration; // in seconds
} Task;

Task taskList[MAX_TASKS];
int taskCount = 0;
pthread_mutex_t lock;

void* runTask(void* arg) {
    Task* task = (Task*)arg;
    time_t startTime = time(NULL);

    printf("Task '%s' started. It will run for %d seconds every %d seconds.\n", 
            task->taskName, task->duration, task->interval);
    
    while (1) {
        // Calculate the time passed since the last execution
        if (difftime(time(NULL), startTime) >= task->interval) {
            startTime = time(NULL);

            // Simulate task execution
            printf("Task '%s' is executing...\n", task->taskName);
            sleep(task->duration);
            printf("Task '%s' completed execution.\n", task->taskName);
        }
    }
    return NULL;
}

void addTask(const char* name, int interval, int duration) {
    if (taskCount >= MAX_TASKS) {
        printf("Max task limit reached. Cannot add more tasks.\n");
        return;
    }
    
    pthread_mutex_lock(&lock);
    strcpy(taskList[taskCount].taskName, name);
    taskList[taskCount].interval = interval;
    taskList[taskCount].duration = duration;
    taskCount++;
    pthread_mutex_unlock(&lock);
}

void printTasks() {
    printf("Scheduled Tasks:\n");
    pthread_mutex_lock(&lock);
    for (int i = 0; i < taskCount; i++) {
        printf("Task Name: %s, Interval: %d seconds, Duration: %d seconds\n",
                taskList[i].taskName,
                taskList[i].interval,
                taskList[i].duration);
    }
    pthread_mutex_unlock(&lock);
}

int main() {
    pthread_t threads[MAX_TASKS];
    pthread_mutex_init(&lock, NULL);

    // Add some example tasks
    addTask("Task 1", 5, 2); // Run every 5 seconds, lasts 2 seconds
    addTask("Task 2", 3, 1); // Run every 3 seconds, lasts 1 second
    addTask("Task 3", 10, 3); // Run every 10 seconds, lasts 3 seconds

    // Print scheduled tasks
    printTasks();

    // Create threads to run tasks
    for (int i = 0; i < taskCount; i++) {
        if (pthread_create(&threads[i], NULL, runTask, (void*)&taskList[i]) != 0) {
            printf("Error creating thread for %s\n", taskList[i].taskName);
            exit(1);
        }
    }

    // Wait for threads to finish (they won't, running indefinitely)
    for (int i = 0; i < taskCount; i++) {
        pthread_join(threads[i], NULL);
    }

    pthread_mutex_destroy(&lock);
    return 0;
}