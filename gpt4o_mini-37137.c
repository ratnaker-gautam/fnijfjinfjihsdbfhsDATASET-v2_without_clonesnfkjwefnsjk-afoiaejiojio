//GPT-4o-mini DATASET v1.0 Category: Task Scheduler ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <signal.h>
#include <time.h>
#include <string.h>

#define MAX_TASKS 10
#define TASK_NAME_LENGTH 50

typedef struct {
    char name[TASK_NAME_LENGTH];
    time_t startTime;
    unsigned int interval; // in seconds
    void (*taskFunction)(void);
    int running;
} Task;

Task tasks[MAX_TASKS];
int taskCount = 0;
pthread_mutex_t taskMutex;

void executeTask(void (*taskFunction)(void)) {
    if (taskFunction != NULL) {
        taskFunction();
    }
}

void* taskScheduler(void* arg) {
    while (1) {
        time_t currentTime = time(NULL);
        pthread_mutex_lock(&taskMutex);
        for (int i = 0; i < taskCount; i++) {
            if (tasks[i].running && difftime(currentTime, tasks[i].startTime) >= tasks[i].interval) {
                executeTask(tasks[i].taskFunction);
                tasks[i].startTime = currentTime;
            }
        }
        pthread_mutex_unlock(&taskMutex);
        sleep(1); // check every second
    }
    return NULL;
}

void addTask(const char* name, unsigned int interval, void (*taskFunction)(void)) {
    pthread_mutex_lock(&taskMutex);
    if (taskCount < MAX_TASKS) {
        strncpy(tasks[taskCount].name, name, TASK_NAME_LENGTH);
        tasks[taskCount].startTime = time(NULL);
        tasks[taskCount].interval = interval;
        tasks[taskCount].taskFunction = taskFunction;
        tasks[taskCount].running = 1; // mark as running
        taskCount++;
    } else {
        printf("Max task limit reached. Unable to add task: %s\n", name);
    }
    pthread_mutex_unlock(&taskMutex);
}

void removeTask(const char* name) {
    pthread_mutex_lock(&taskMutex);
    for (int i = 0; i < taskCount; i++) {
        if (strcmp(tasks[i].name, name) == 0) {
            // Shift tasks down
            for (int j = i; j < taskCount - 1; j++) {
                tasks[j] = tasks[j + 1];
            }
            taskCount--;
            printf("Task %s removed.\n", name);
            break;
        }
    }
    pthread_mutex_unlock(&taskMutex);
}

void sampleTask1(void) {
    printf("Executing Task 1: Hello from Task 1 at %ld\n", time(NULL));
}

void sampleTask2(void) {
    printf("Executing Task 2: Hello from Task 2 at %ld\n", time(NULL));
}

void signalHandler(int signum) {
    printf("Terminating Scheduler...\n");
    exit(0);
}

int main() {
    signal(SIGINT, signalHandler);
    pthread_t schedulerThread;
    pthread_mutex_init(&taskMutex, NULL);

    addTask("Task1", 5, sampleTask1);
    addTask("Task2", 3, sampleTask2);

    printf("Starting task scheduler...\n");
    if (pthread_create(&schedulerThread, NULL, taskScheduler, NULL)) {
        fprintf(stderr, "Error creating scheduler thread\n");
        return 1;
    }

    // Main loop for user input
    char command[100];
    while (1) {
        printf("Enter command (add/remove/exit): ");
        fgets(command, sizeof(command), stdin);
        command[strcspn(command, "\n")] = 0; // Remove newline

        if (strcmp(command, "exit") == 0) {
            break;
        } else if (strncmp(command, "add", 3) == 0) {
            char name[50];
            unsigned int interval;
            sscanf(command + 4, "%s %u", name, &interval);
            addTask(name, interval, sampleTask1); // Using sampleTask1 for simplicity
        } else if (strncmp(command, "remove", 6) == 0) {
            char name[50];
            sscanf(command + 7, "%s", name);
            removeTask(name);
        } else {
            printf("Unknown command\n");
        }
    }

    pthread_cancel(schedulerThread);
    pthread_join(schedulerThread, NULL);
    pthread_mutex_destroy(&taskMutex);
    printf("Scheduler has been terminated.\n");
    return 0;
}