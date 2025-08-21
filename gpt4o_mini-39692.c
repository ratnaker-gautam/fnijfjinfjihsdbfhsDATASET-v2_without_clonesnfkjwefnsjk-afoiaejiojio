//GPT-4o-mini DATASET v1.0 Category: Task Scheduler ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <time.h>
#include <pthread.h>

#define MAX_TASKS 10
#define TASK_NAME_LEN 20

typedef struct {
    char name[TASK_NAME_LEN];
    int interval; // in seconds
    int duration; // in seconds
    int remaining_time; // to keep track of remaining time
} Task;

Task taskList[MAX_TASKS];
int taskCount = 0;
pthread_mutex_t taskMutex;

// Function to add a new task
void addTask(char *name, int interval, int duration) {
    pthread_mutex_lock(&taskMutex);
    
    if (taskCount < MAX_TASKS) {
        strncpy(taskList[taskCount].name, name, TASK_NAME_LEN);
        taskList[taskCount].interval = interval;
        taskList[taskCount].duration = duration;
        taskList[taskCount].remaining_time = duration;
        taskCount++;
        printf("Task '%s' added with interval %d seconds and duration %d seconds.\n", name, interval, duration);
    } else {
        printf("Cannot add more tasks; the limit of %d tasks has been reached.\n", MAX_TASKS);
    }
    
    pthread_mutex_unlock(&taskMutex);
}

// Function to display all tasks
void displayTasks() {
    pthread_mutex_lock(&taskMutex);
    
    printf("\nCurrent Tasks:\n");
    for (int i = 0; i < taskCount; i++) {
        printf("Task Name: %s, Interval: %d seconds, Duration: %d seconds, Remaining Time: %d seconds\n",
               taskList[i].name, taskList[i].interval, taskList[i].duration, taskList[i].remaining_time);
    }

    pthread_mutex_unlock(&taskMutex);
}

// Function to run each task
void *runTask(void *arg) {
    Task *task = (Task *)arg;
    
    while (task->remaining_time > 0) {
        sleep(task->remaining_time);
        printf("Task '%s' is running for %d seconds.\n", task->name, task->duration);
        sleep(task->duration);
        task->remaining_time -= task->duration;
        
        if (task->remaining_time <= 0) {
            printf("Task '%s' has completed its work.\n", task->name);
        }
    }
    return NULL;
}

// Function to schedule tasks
void scheduleTasks() {
    pthread_t threads[MAX_TASKS];
    
    for (int i = 0; i < taskCount; i++) {
        while (taskList[i].remaining_time > 0) {
            pthread_create(&threads[i], NULL, runTask, (void *)&taskList[i]);
            sleep(taskList[i].interval);
        }
    }
    
    for (int i = 0; i < taskCount; i++) {
        pthread_join(threads[i], NULL);
    }
}

int main() {
    pthread_mutex_init(&taskMutex, NULL);
    
    addTask("Task1", 5, 3);
    addTask("Task2", 2, 2);
    addTask("Task3", 10, 4);
    
    displayTasks();
    
    printf("\nStarting task scheduling...\n");
    scheduleTasks();
    
    pthread_mutex_destroy(&taskMutex);
    
    return 0;
}