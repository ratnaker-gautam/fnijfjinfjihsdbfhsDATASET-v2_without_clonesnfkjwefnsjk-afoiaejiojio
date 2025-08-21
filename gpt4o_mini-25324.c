//GPT-4o-mini DATASET v1.0 Category: Task Scheduler ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <unistd.h>

#define MAX_TASKS 10
#define TASK_NAME_LEN 50

typedef struct {
    char name[TASK_NAME_LEN];
    int interval; // interval in seconds
    int duration; // duration in seconds
} Task;

void executeTask(Task task) {
    printf("Starting task: %s\n", task.name);
    sleep(task.duration); // simulate task duration
    printf("Finished task: %s\n", task.name);
}

void runScheduler(Task tasks[], int taskCount) {
    time_t startTime, currentTime;
    
    while (1) {
        startTime = time(NULL);
        
        for (int i = 0; i < taskCount; i++) {
            if (difftime(startTime, currentTime) >= tasks[i].interval) {
                executeTask(tasks[i]);
                currentTime = time(NULL);
            }
        }
        
        sleep(1); // wait for one second before checking again
    }
}

int main() {
    Task tasks[MAX_TASKS] = {
        {"Task 1", 5, 2}, // Executes every 5 seconds for 2 seconds
        {"Task 2", 10, 3}, // Executes every 10 seconds for 3 seconds
        {"Task 3", 8, 4}, // Executes every 8 seconds for 4 seconds
        {"Task 4", 15, 2}, // Executes every 15 seconds for 2 seconds
        {"Task 5", 12, 5} // Executes every 12 seconds for 5 seconds
    };

    int taskCount = 5; // Number of initialized tasks

    time_t currentTime = time(NULL);
    runScheduler(tasks, taskCount);
    
    return 0;
}