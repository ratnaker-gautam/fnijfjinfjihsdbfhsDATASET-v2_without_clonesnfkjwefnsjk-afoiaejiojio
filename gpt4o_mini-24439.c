//GPT-4o-mini DATASET v1.0 Category: Task Scheduler ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>
#include <pthread.h>

#define MAX_TASKS 10
#define TASK_NAME_LENGTH 50

// Structure to define a task
typedef struct {
    char name[TASK_NAME_LENGTH];
    int delay; // Delay in seconds
    int repeat; // If non-zero, repeat after delay
} Task;

Task task_list[MAX_TASKS];
int task_count = 0;

// Function to execute a task
void* execute_task(void* arg) {
    Task* task = (Task*) arg;

    sleep(task->delay); // Wait for the specified delay

    while (1) {
        printf("Executing Task: %s\n", task->name);
        // Simulate task execution
        sleep(1); // Task executes for 1 second
        
        if (task->repeat == 0) {
            break; // Stop if not set to repeat
        }

        sleep(task->delay); // Delay before next execution
    }

    return NULL;
}

// Function to create a new task
void create_task(const char* name, int delay, int repeat) {
    if (task_count < MAX_TASKS) {
        strncpy(task_list[task_count].name, name, TASK_NAME_LENGTH);
        task_list[task_count].delay = delay;
        task_list[task_count].repeat = repeat;
        task_count++;
        printf("Task '%s' created with delay %d seconds. Repeat: %s.\n",
            name, delay, repeat ? "Yes" : "No");
    } else {
        printf("Maximum number of tasks reached.\n");
    }
}

// Function to start the scheduler
void start_scheduler() {
    pthread_t threads[MAX_TASKS];

    for (int i = 0; i < task_count; i++) {
        if (pthread_create(&threads[i], NULL, execute_task, (void*)&task_list[i]) != 0) {
            printf("Error creating thread for task '%s'\n", task_list[i].name);
        }
    }

    // Wait for all threads to finish
    for (int i = 0; i < task_count; i++) {
        pthread_join(threads[i], NULL);
    }
}

int main() {
    // Initialize tasks
    create_task("Task 1", 2, 1); // Run every 2 seconds
    create_task("Task 2", 5, 0); // Run once after 5 seconds
    create_task("Task 3", 3, 1); // Run every 3 seconds
    create_task("Task 4", 10, 0); // Run once after 10 seconds

    // Start the scheduler
    start_scheduler();

    printf("All tasks completed.\n");
    return 0;
}