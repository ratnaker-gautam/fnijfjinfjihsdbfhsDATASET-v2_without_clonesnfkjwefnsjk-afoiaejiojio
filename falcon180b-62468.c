//Falcon-180B DATASET v1.0 Category: Task Scheduler ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>

// Define the maximum number of tasks
#define MAX_TASKS 10

// Define the task structure
typedef struct {
    int id;
    int period;
    int burst;
    int wait;
    int turnaround;
} Task;

// Define the task queue
Task taskQueue[MAX_TASKS];

// Define the number of tasks
int numTasks = 0;

// Define the current time and quantum
int currentTime = 0;
int quantum = 2;

// Define the function to execute a task
void* executeTask(void* arg) {
    int taskId = *(int*) arg;
    int burstTime = taskQueue[taskId].burst;

    // Execute the task
    for (int i = 0; i < burstTime; i++) {
        printf("Task %d is executing...\n", taskId);
        sleep(1);
    }

    // Update the turnaround time
    taskQueue[taskId].turnaround = currentTime - taskQueue[taskId].wait - burstTime;

    // Exit the thread
    pthread_exit(NULL);
}

// Define the function to schedule tasks
void scheduleTasks() {
    while (numTasks > 0) {
        // Find the next task to execute
        int nextTaskId = -1;
        for (int i = 0; i < numTasks; i++) {
            if (taskQueue[i].wait <= currentTime && taskQueue[i].period > 0) {
                nextTaskId = i;
                break;
            }
        }

        // Execute the next task
        if (nextTaskId!= -1) {
            pthread_t threadId;
            pthread_create(&threadId, NULL, executeTask, &nextTaskId);
            printf("Task %d is scheduled at time %d...\n", nextTaskId, currentTime);
            taskQueue[nextTaskId].wait = currentTime + taskQueue[nextTaskId].period;
            currentTime += taskQueue[nextTaskId].burst;
        } else {
            // No task is ready to execute
            sleep(1);
        }
    }
}

// Define the main function
int main() {
    // Initialize the random seed
    srand(time(NULL));

    // Create tasks
    for (int i = 0; i < MAX_TASKS; i++) {
        taskQueue[i].id = i;
        taskQueue[i].period = rand() % 10 + 1;
        taskQueue[i].burst = rand() % 10 + 1;
        taskQueue[i].wait = 0;
        taskQueue[i].turnaround = 0;
    }

    // Schedule tasks
    numTasks = MAX_TASKS;
    while (numTasks > 0) {
        scheduleTasks();
    }

    // Print the Gantt chart
    printf("\nGantt Chart:\n");
    for (int i = 0; i < MAX_TASKS; i++) {
        printf("Task %d: ", i);
        for (int j = 0; j < taskQueue[i].period; j++) {
            if (taskQueue[i].wait <= j && taskQueue[i].wait + taskQueue[i].burst > j) {
                printf("X ");
            } else {
                printf("- ");
            }
        }
        printf("\n");
    }

    return 0;
}