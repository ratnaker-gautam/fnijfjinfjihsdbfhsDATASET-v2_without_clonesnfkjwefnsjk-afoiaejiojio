//GPT-4o-mini DATASET v1.0 Category: Task Scheduler ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <time.h>
#include <string.h>

#define MAX_TASKS 10
#define TASK_NAME_LENGTH 50

typedef struct {
    char name[TASK_NAME_LENGTH];
    int interval; // seconds
    int duration; // seconds
} Task;

Task taskList[MAX_TASKS];
int taskCount = 0;
pthread_mutex_t lock;

void* executeTask(void* arg) {
    Task* task = (Task*) arg;
    while (1) {
        printf("Executing task: %s\n", task->name);
        sleep(task->duration);
        printf("Task %s completed.\n", task->name);
        sleep(task->interval - task->duration);
    }
    return NULL;
}

void addTask(char* name, int interval, int duration) {
    if (taskCount >= MAX_TASKS) {
        printf("Maximum task limit reached.\n");
        return;
    }

    pthread_mutex_lock(&lock);
    
    strcpy(taskList[taskCount].name, name);
    taskList[taskCount].interval = interval;
    taskList[taskCount].duration = duration;
    taskCount++;

    pthread_mutex_unlock(&lock);
}

void listTasks() {
    printf("Scheduled Tasks:\n");
    for (int i = 0; i < taskCount; i++) {
        printf("%d: %s (Interval: %d seconds, Duration: %d seconds)\n", 
               i + 1, taskList[i].name, taskList[i].interval, taskList[i].duration);
    }
}

int main() {
    pthread_mutex_init(&lock, NULL);
    pthread_t threads[MAX_TASKS];

    while (1) {
        char command[100];
        printf("Enter command (add/list/exit): ");
        fgets(command, sizeof(command), stdin);
        command[strcspn(command, "\n")] = 0;  // Remove newline character

        if (strcmp(command, "add") == 0) {
            char taskName[TASK_NAME_LENGTH];
            int interval, duration;

            printf("Enter task name: ");
            fgets(taskName, sizeof(taskName), stdin);
            taskName[strcspn(taskName, "\n")] = 0;  // Remove newline character

            printf("Enter task interval (seconds): ");
            scanf("%d", &interval);
            printf("Enter task duration (seconds): ");
            scanf("%d", &duration);
            getchar(); // consume newline

            addTask(taskName, interval, duration);
            
            // Create a new thread for each task
            pthread_create(&threads[taskCount - 1], NULL, executeTask, (void*)&taskList[taskCount - 1]);

        } else if (strcmp(command, "list") == 0) {
            listTasks();
        } else if (strcmp(command, "exit") == 0) {
            break;
        } else {
            printf("Invalid command. Please enter 'add', 'list', or 'exit'.\n");
        }
    }

    // Cleanup and exit
    pthread_mutex_destroy(&lock);
    for (int i = 0; i < taskCount; i++) {
        pthread_cancel(threads[i]);  // Cancel the tasks (this is optional)
    }
    
    printf("Exiting task scheduler. Goodbye!\n");
    return 0;
}