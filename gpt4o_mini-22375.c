//GPT-4o-mini DATASET v1.0 Category: Task Scheduler ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>
#include <string.h>

#define MAX_TASKS 5

typedef struct {
    char name[50];
    int hour;
    int minute;
    void (*taskFunction)(void);
} Task;

void taskOne() {
    printf("Task One is executed at %s\n", asctime(localtime(&(time_t){time(NULL)})));
}

void taskTwo() {
    printf("Task Two is executed at %s\n", asctime(localtime(&(time_t){time(NULL)})));
}

void addTask(Task* tasks, int* taskCount, const char* name, int hour, int minute, void (*taskFunction)(void)) {
    if (*taskCount < MAX_TASKS) {
        strncpy(tasks[*taskCount].name, name, 50);
        tasks[*taskCount].hour = hour;
        tasks[*taskCount].minute = minute;
        tasks[*taskCount].taskFunction = taskFunction;
        (*taskCount)++;
    } else {
        printf("Task limit reached! Can't add more tasks.\n");
    }
}

void runScheduler(Task* tasks, int taskCount) {
    while (1) {
        time_t now;
        struct tm *local;
        time(&now);
        local = localtime(&now);

        for (int i = 0; i < taskCount; i++) {
            if (tasks[i].hour == local->tm_hour && tasks[i].minute == local->tm_min) {
                tasks[i].taskFunction();
                sleep(60); // Wait a full minute to avoid repeating the task within the same minute
            }
        }
        sleep(30); // Check every 30 seconds for scheduled tasks
    }
}

int main() {
    Task tasks[MAX_TASKS];
    int taskCount = 0;

    // Define some tasks
    addTask(tasks, &taskCount, "Print Hello", 14, 30, taskOne); // Schedule for 14:30
    addTask(tasks, &taskCount, "Print World", 14, 31, taskTwo); // Schedule for 14:31

    printf("Task Scheduler started...\n");
    printf("Current time: %s", asctime(localtime(&(time_t){time(NULL)})));

    // Run the scheduler
    runScheduler(tasks, taskCount);

    return 0;
}