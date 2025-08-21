//Falcon2-11B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    // Array of tasks with arrival and burst time
    int tasks[5][2] = {{1, 3}, {2, 2}, {3, 5}, {4, 4}, {5, 1}};
    int n = sizeof(tasks) / sizeof(tasks[0]);

    // Priority queue to store tasks
    struct task {
        int arrivalTime;
        int burstTime;
        int priority;
    };
    struct task tasksQueue[n];

    srand(time(NULL));

    // Initialize arrival times
    for (int i = 0; i < n; i++) {
        tasksQueue[i].arrivalTime = tasks[i][0];
        tasksQueue[i].burstTime = tasks[i][1];
    }

    // Sort tasks based on arrival time
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (tasksQueue[j].arrivalTime > tasksQueue[j + 1].arrivalTime) {
                struct task temp = tasksQueue[j];
                tasksQueue[j] = tasksQueue[j + 1];
                tasksQueue[j + 1] = temp;
            }
        }
    }

    // Assign priorities to tasks
    for (int i = 0; i < n; i++) {
        tasksQueue[i].priority = rand() % 100;
    }

    // Sort tasks based on priority
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (tasksQueue[j].priority > tasksQueue[j + 1].priority) {
                struct task temp = tasksQueue[j];
                tasksQueue[j] = tasksQueue[j + 1];
                tasksQueue[j + 1] = temp;
            }
        }
    }

    // Print sorted tasks
    printf("Sorted tasks based on arrival time:\n");
    for (int i = 0; i < n; i++) {
        printf("Task %d: %d, %d\n", i + 1, tasksQueue[i].arrivalTime, tasksQueue[i].burstTime);
    }

    printf("\nSorted tasks based on priority:\n");
    for (int i = 0; i < n; i++) {
        printf("Task %d: %d, %d\n", i + 1, tasksQueue[i].arrivalTime, tasksQueue[i].burstTime);
    }

    return 0;
}