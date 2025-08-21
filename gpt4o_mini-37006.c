//GPT-4o-mini DATASET v1.0 Category: Task Scheduler ; Style: automated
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
    int interval; // interval in seconds
    int runTime;  // how many times to run
} Task;

Task tasks[MAX_TASKS];
int taskCount = 0;
pthread_mutex_t taskMutex;

void *runTask(void *arg) {
    Task *task = (Task *)arg;
    
    for (int i = 0; i < task->runTime; i++) {
        sleep(task->interval);
        printf("Task '%s' executed at %ld\n", task->name, time(NULL));
    }
    
    return NULL;
}

void addTask(const char *name, int interval, int runTime) {
    pthread_mutex_lock(&taskMutex);
    
    if (taskCount < MAX_TASKS) {
        strncpy(tasks[taskCount].name, name, TASK_NAME_LENGTH);
        tasks[taskCount].interval = interval;
        tasks[taskCount].runTime = runTime;
        pthread_t thread;
        pthread_create(&thread, NULL, runTask, (void *)&tasks[taskCount]);
        pthread_detach(thread); // detach thread to avoid memory leak
        taskCount++;
    } else {
        printf("Cannot add more tasks, maximum limit reached (%d)\n", MAX_TASKS);
    }
    
    pthread_mutex_unlock(&taskMutex);
}

void printTasks() {
    pthread_mutex_lock(&taskMutex);

    printf("Current Tasks:\n");
    for (int i = 0; i < taskCount; i++) {
        printf(" - %s: every %d seconds, will run %d times\n",
            tasks[i].name, tasks[i].interval, tasks[i].runTime);
    }

    pthread_mutex_unlock(&taskMutex);
}

int main() {
    pthread_mutex_init(&taskMutex, NULL);
    
    char command[100];
    char taskName[TASK_NAME_LENGTH];
    int interval;
    int runTime;

    while (1) {
        printf("\nCommand (add/show/exit): ");
        fgets(command, sizeof(command), stdin);
        command[strcspn(command, "\n")] = 0; // remove newline

        if (strcmp(command, "add") == 0) {
            printf("Enter task name: ");
            fgets(taskName, TASK_NAME_LENGTH, stdin);
            taskName[strcspn(taskName, "\n")] = 0; // remove newline

            printf("Enter interval (seconds): ");
            scanf("%d", &interval);
            printf("Enter run times: ");
            scanf("%d", &runTime);
            getchar(); // Consume the newline character

            addTask(taskName, interval, runTime);
        } else if (strcmp(command, "show") == 0) {
            printTasks();
        } else if (strcmp(command, "exit") == 0) {
            break;
        } else {
            printf("Unknown command!\n");
        }
    }

    pthread_mutex_destroy(&taskMutex);
    return 0;
}