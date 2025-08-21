//GPT-4o-mini DATASET v1.0 Category: Task Scheduler ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>
#include <pthread.h>

#define MAX_TASKS 10
#define TASK_NAME_LEN 50
#define SLEEP_TIME 1

typedef struct {
    char name[TASK_NAME_LEN];
    int interval;
    void (*taskFunction)();
} Task;

Task taskList[MAX_TASKS];
int taskCount = 0;

void addTask(const char *name, int interval, void (*taskFunction)()) {
    if (taskCount < MAX_TASKS) {
        strncpy(taskList[taskCount].name, name, TASK_NAME_LEN);
        taskList[taskCount].interval = interval;
        taskList[taskCount].taskFunction = taskFunction;
        taskCount++;
    } else {
        printf("Task list is full. Cannot add more tasks.\n");
    }
}

void* runTask(void* arg) {
    Task* task = (Task*)arg;
    while (1) {
        sleep(task->interval);
        printf("Executing task: %s\n", task->name);
        task->taskFunction();
    }
    return NULL;
}

void sampleTask1() {
    printf("Sample Task 1 executed at %ld\n", time(NULL));
}

void sampleTask2() {
    printf("Sample Task 2 executed at %ld\n", time(NULL));
}

void sampleTask3() {
    printf("Sample Task 3 executed at %ld\n", time(NULL));
}

void startScheduler() {
    pthread_t threads[MAX_TASKS];
    
    for (int i = 0; i < taskCount; i++) {
        if (pthread_create(&threads[i], NULL, runTask, (void*)&taskList[i]) != 0) {
            printf("Error creating thread for task: %s\n", taskList[i].name);
        }
    }

    for (int i = 0; i < taskCount; i++) {
        pthread_detach(threads[i]);
    }
}

void displayTasks() {
    printf("Scheduled Tasks:\n");
    for (int i = 0; i < taskCount; i++) {
        printf("Task %d: %s, Interval: %d seconds\n", i + 1, taskList[i].name, taskList[i].interval);
    }
}

int main() {
    addTask("Task 1", 2, sampleTask1);
    addTask("Task 2", 3, sampleTask2);
    addTask("Task 3", 5, sampleTask3);
    
    displayTasks();
    
    startScheduler();

    // Keep the main thread alive to let the scheduled tasks run
    while (1) {
        sleep(SLEEP_TIME);
    }

    return 0;
}