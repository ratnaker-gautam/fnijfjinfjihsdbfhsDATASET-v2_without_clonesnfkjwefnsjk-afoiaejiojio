//Falcon-180B DATASET v1.0 Category: Task Scheduler ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_TASKS 100 // Maximum number of tasks
#define MAX_PRIORITY 10 // Maximum priority level

typedef struct task {
    char name[50]; // Task name
    int priority; // Task priority
    int time; // Task execution time
    int period; // Task period (if periodic)
    int deadline; // Task deadline
    int count; // Number of times task has been executed
    int next_execution; // Time of next execution
} Task;

int create_task(Task *tasks, int num_tasks, char *name, int priority, int time, int period, int deadline) {
    int i;
    for (i = 0; i < num_tasks; i++) {
        if (tasks[i].name[0] == '\0') { // Empty slot found
            strcpy(tasks[i].name, name);
            tasks[i].priority = priority;
            tasks[i].time = time;
            tasks[i].period = period;
            tasks[i].deadline = deadline;
            tasks[i].count = 0;
            tasks[i].next_execution = 0;
            return i;
        }
    }
    return -1; // No empty slot found
}

int delete_task(Task *tasks, int num_tasks, char *name) {
    int i;
    for (i = 0; i < num_tasks; i++) {
        if (strcmp(tasks[i].name, name) == 0) {
            tasks[i].name[0] = '\0'; // Mark as empty slot
            return i;
        }
    }
    return -1; // Task not found
}

int execute_task(Task *tasks, int num_tasks, int current_time) {
    int i;
    for (i = 0; i < num_tasks; i++) {
        if (tasks[i].name[0]!= '\0' && tasks[i].next_execution <= current_time) {
            tasks[i].next_execution += tasks[i].period;
            tasks[i].count++;
            printf("Executing task %s at time %d\n", tasks[i].name, current_time);
            if (tasks[i].count == tasks[i].deadline) {
                printf("Task %s has reached its deadline at time %d\n", tasks[i].name, current_time);
            }
        }
    }
    return 0;
}

int main() {
    Task tasks[MAX_TASKS];
    int num_tasks = 0;

    srand(time(NULL));

    // Create tasks
    create_task(tasks, MAX_TASKS, "Task 1", 3, 5, 10, 50);
    create_task(tasks, MAX_TASKS, "Task 2", 5, 10, 20, 100);
    create_task(tasks, MAX_TASKS, "Task 3", 1, 15, 0, 0);
    num_tasks = 3;

    // Execute tasks
    int current_time = 0;
    while (current_time < 100) {
        execute_task(tasks, num_tasks, current_time);
        current_time += 1;
    }

    // Delete tasks
    delete_task(tasks, MAX_TASKS, "Task 1");
    delete_task(tasks, MAX_TASKS, "Task 2");
    num_tasks = 1;

    // Execute remaining task
    while (current_time < 150) {
        execute_task(tasks, num_tasks, current_time);
        current_time += 1;
    }

    return 0;
}