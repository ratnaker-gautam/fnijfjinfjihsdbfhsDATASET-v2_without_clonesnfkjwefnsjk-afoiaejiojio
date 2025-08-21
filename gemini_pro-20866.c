//GEMINI-pro DATASET v1.0 Category: Task Scheduler ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_TASKS 10
#define MAX_NAME_LENGTH 32

typedef struct {
    char name[MAX_NAME_LENGTH];
    int priority;
    int time;
    int status; // 0 = not started, 1 = running, 2 = finished
} task;

task tasks[MAX_TASKS];
int num_tasks = 0;

void add_task() {
    if (num_tasks >= MAX_TASKS) {
        printf("Error: Task list is full.\n");
        return;
    }

    char name[MAX_NAME_LENGTH];
    int priority, time;

    printf("Enter task name: ");
    scanf("%s", name);

    printf("Enter task priority (1-10): ");
    scanf("%d", &priority);

    printf("Enter task time (in minutes): ");
    scanf("%d", &time);

    strcpy(tasks[num_tasks].name, name);
    tasks[num_tasks].priority = priority;
    tasks[num_tasks].time = time;
    tasks[num_tasks].status = 0;

    num_tasks++;
}

void delete_task() {
    char name[MAX_NAME_LENGTH];

    printf("Enter task name to delete: ");
    scanf("%s", name);

    for (int i = 0; i < num_tasks; i++) {
        if (strcmp(tasks[i].name, name) == 0) {
            for (int j = i; j < num_tasks - 1; j++) {
                tasks[j] = tasks[j + 1];
            }
            num_tasks--;
            return;
        }
    }

    printf("Error: Task not found.\n");
}

void list_tasks() {
    printf("Tasks:\n");
    for (int i = 0; i < num_tasks; i++) {
        printf("%s (%d, %d minutes)\n", tasks[i].name, tasks[i].priority, tasks[i].time);
    }
}

void run_tasks() {
    while (num_tasks > 0) {
        // Find the highest priority task that is not finished
        int highest_priority = 0;
        int highest_priority_index = -1;
        for (int i = 0; i < num_tasks; i++) {
            if (tasks[i].status == 0 && tasks[i].priority > highest_priority) {
                highest_priority = tasks[i].priority;
                highest_priority_index = i;
            }
        }

        // If no task is available, wait for a second and try again
        if (highest_priority_index == -1) {
            sleep(1);
            continue;
        }

        // Run the task
        tasks[highest_priority_index].status = 1;
        printf("Running task %s\n", tasks[highest_priority_index].name);
        sleep(tasks[highest_priority_index].time * 60); // Simulate running the task for the specified time in minutes

        // Mark the task as finished
        tasks[highest_priority_index].status = 2;
        num_tasks--;
    }
}

int main() {
    // Initialize the task list
    num_tasks = 0;

    // Add some sample tasks
    strcpy(tasks[0].name, "Task 1"); tasks[0].priority = 5; tasks[0].time = 10;
    strcpy(tasks[1].name, "Task 2"); tasks[1].priority = 7; tasks[1].time = 15;
    strcpy(tasks[2].name, "Task 3"); tasks[2].priority = 3; tasks[2].time = 5;

    num_tasks = 3;

    // Print the initial task list
    list_tasks();

    // Run the task scheduler
    run_tasks();

    // Print the final task list
    list_tasks();

    return 0;
}