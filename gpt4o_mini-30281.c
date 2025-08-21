//GPT-4o-mini DATASET v1.0 Category: Task Scheduler ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <pthread.h>
#include <time.h>

#define MAX_TASKS 10
#define MAX_TASK_NAME 50

typedef struct {
    char name[MAX_TASK_NAME];
    int interval; // in seconds
    int nextRun;
} Task;

Task taskList[MAX_TASKS];
int taskCount = 0;

void* task_runner(void* arg) {
    Task* task = (Task*) arg;
    while(1) {
        time_t currentTime = time(NULL);
        if(currentTime >= task->nextRun) {
            printf("Running task: %s\n", task->name);
            task->nextRun = currentTime + task->interval;
        }
        sleep(1); // sleep for a second
    }
    return NULL;
}

void add_task(const char* name, int interval) {
    if(taskCount < MAX_TASKS) {
        strncpy(taskList[taskCount].name, name, MAX_TASK_NAME);
        taskList[taskCount].interval = interval;
        taskList[taskCount].nextRun = time(NULL) + interval;
        pthread_t thread;
        pthread_create(&thread, NULL, task_runner, &taskList[taskCount]);
        pthread_detach(thread); // automatically clean up thread
        taskCount++;
    } else {
        printf("Maximum task limit reached!\n");
    }
}

int main() {
    printf("Welcome to the Task Scheduler Puzzle!\n");
    
    // Add some tasks
    add_task("Task 1: Print Hello", 3);
    add_task("Task 2: Count to 5", 5);
    add_task("Task 3: Display Time", 2);
    
    // Puzzle starts here
    while (1) {
        printf("\nPuzzle Menu:\n");
        printf("1: Add a new task\n");
        printf("2: Show current tasks\n");
        printf("3: Exit\n");
        
        int choice;
        printf("Enter your choice: ");
        scanf("%d", &choice);
        
        if(choice == 1) {
            char taskName[MAX_TASK_NAME];
            int interval;
            printf("Enter task name: ");
            scanf("%s", taskName);
            printf("Enter interval in seconds: ");
            scanf("%d", &interval);
            add_task(taskName, interval);
        } else if(choice == 2) {
            printf("Current Tasks:\n");
            for(int i = 0; i < taskCount; i++) {
                printf("%s - every %d seconds\n", taskList[i].name, taskList[i].interval);
            }
        } else if(choice == 3) {
            printf("Exiting the Task Scheduler...\n");
            break;
        } else {
            printf("Unknown choice! Please try again.\n");
        }
        
        sleep(1); // Prevents busy waiting
    }

    return 0;
}