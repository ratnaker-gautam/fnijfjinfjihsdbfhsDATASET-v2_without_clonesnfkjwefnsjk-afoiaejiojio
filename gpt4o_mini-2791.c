//GPT-4o-mini DATASET v1.0 Category: Task Scheduler ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>
#include <pthread.h>
#include <string.h>

#define MAX_TASKS 10
#define TASK_NAME_LEN 50

typedef struct Task {
    char name[TASK_NAME_LEN];
    int interval; // seconds
    int duration; // seconds
    int executionCount;
    int isActive;
} Task;

Task taskList[MAX_TASKS];
int taskCount = 0;
pthread_mutex_t taskMutex;

void* taskScheduler(void* arg) {
    while (1) {
        pthread_mutex_lock(&taskMutex);
        for (int i = 0; i < taskCount; i++) {
            if (taskList[i].isActive && (time(NULL) % taskList[i].interval == 0)) {
                taskList[i].executionCount++;
                printf("Executing Task: %s (Execution Count: %d)\n", taskList[i].name, taskList[i].executionCount);
                sleep(taskList[i].duration);
                printf("Task %s completed after %d seconds.\n", taskList[i].name, taskList[i].duration);
            }
        }
        pthread_mutex_unlock(&taskMutex);
        sleep(1);
    }
    return NULL;
}

void addTask(char* name, int interval, int duration) {
    pthread_mutex_lock(&taskMutex);
    if (taskCount < MAX_TASKS) {
        strncpy(taskList[taskCount].name, name, TASK_NAME_LEN - 1);
        taskList[taskCount].name[TASK_NAME_LEN - 1] = '\0';
        taskList[taskCount].interval = interval;
        taskList[taskCount].duration = duration;
        taskList[taskCount].executionCount = 0;
        taskList[taskCount].isActive = 1;
        taskCount++;
        printf("Added Task: %s, Interval: %d seconds, Duration: %d seconds\n", name, interval, duration);
    } else {
        printf("Task list is full! Unable to add new task: %s\n", name);
    }
    pthread_mutex_unlock(&taskMutex);
}

void removeTask(char* name) {
    pthread_mutex_lock(&taskMutex);
    for (int i = 0; i < taskCount; i++) {
        if (strcmp(taskList[i].name, name) == 0) {
            taskList[i] = taskList[taskCount - 1];
            taskCount--;
            printf("Removed Task: %s\n", name);
            pthread_mutex_unlock(&taskMutex);
            return;
        }
    }
    printf("Task not found: %s\n", name);
    pthread_mutex_unlock(&taskMutex);
}

void listTasks() {
    pthread_mutex_lock(&taskMutex);
    printf("Current Tasks:\n");
    for (int i = 0; i < taskCount; i++) {
        printf("Task Name: %s, Interval: %d seconds, Duration: %d seconds, Executions: %d\n",
               taskList[i].name, taskList[i].interval, taskList[i].duration, taskList[i].executionCount);
    }
    pthread_mutex_unlock(&taskMutex);
}

int main() {
    pthread_t schedulerThread;
    pthread_mutex_init(&taskMutex, NULL);

    addTask("Task 1", 5, 2);
    addTask("Task 2", 10, 3);
    addTask("Task 3", 15, 5);

    if (pthread_create(&schedulerThread, NULL, taskScheduler, NULL) != 0) {
        fprintf(stderr, "Error creating scheduler thread\n");
        return 1;
    }

    char command[100];
    while (1) {
        printf("Enter a command (list/add/remove/exit): ");
        fgets(command, sizeof(command), stdin);
        command[strcspn(command, "\n")] = 0;  // Remove newline character
        
        if (strcmp(command, "list") == 0) {
            listTasks();
        } else if (strncmp(command, "add ", 4) == 0) {
            char name[TASK_NAME_LEN];
            int interval, duration;
            sscanf(command + 4, "%s %d %d", name, &interval, &duration);
            addTask(name, interval, duration);
        } else if (strncmp(command, "remove ", 7) == 0) {
            char name[TASK_NAME_LEN];
            sscanf(command + 7, "%s", name);
            removeTask(name);
        } else if (strcmp(command, "exit") == 0) {
            printf("Exiting...\n");
            break;
        } else {
            printf("Unknown command!\n");
        }
    }

    pthread_cancel(schedulerThread);
    pthread_join(schedulerThread, NULL);
    pthread_mutex_destroy(&taskMutex);
    
    printf("Program terminated.\n");
    return 0;
}