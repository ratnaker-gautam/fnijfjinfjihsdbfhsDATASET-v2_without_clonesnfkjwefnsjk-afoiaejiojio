//GPT-4o-mini DATASET v1.0 Category: Task Scheduler ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

#define MAX_TASKS 10
#define TASK_NAME_LENGTH 50

typedef struct Task {
    char name[TASK_NAME_LENGTH];
    int execution_time; // in seconds
    int remaining_time; // remaining time for task execution
} Task;

Task tasks[MAX_TASKS];
int task_count = 0;

void add_task(const char *name, int execution_time) {
    if (task_count < MAX_TASKS) {
        strncpy(tasks[task_count].name, name, TASK_NAME_LENGTH);
        tasks[task_count].execution_time = execution_time;
        tasks[task_count].remaining_time = execution_time;
        task_count++;
        printf("Task added: %s with execution time %d seconds.\n", name, execution_time);
    } else {
        printf("Task limit reached. Cannot add more tasks.\n");
    }
}

void execute_tasks() {
    int all_done;
    do {
        all_done = 1;
        for (int i = 0; i < task_count; i++) {
            if (tasks[i].remaining_time > 0) {
                all_done = 0; // At least one task is still remaining
                printf("Executing task: %s for 1 second...\n", tasks[i].name);
                sleep(1); // Simulating task execution
                tasks[i].remaining_time--;

                if (tasks[i].remaining_time == 0) {
                    printf("Task %s completed!\n", tasks[i].name);
                }
            }
        }
    } while (!all_done);
}

int main() {
    printf("Simple Task Scheduler in C\n");
    
    // Adding some tasks
    add_task("Task 1", 5);
    add_task("Task 2", 3);
    add_task("Task 3", 7);

    printf("\nStarting task execution...\n");
    execute_tasks();

    printf("\nAll tasks have been executed.\n");
    
    return 0;
}