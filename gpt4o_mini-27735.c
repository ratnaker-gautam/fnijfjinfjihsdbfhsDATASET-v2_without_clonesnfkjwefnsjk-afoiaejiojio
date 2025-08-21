//GPT-4o-mini DATASET v1.0 Category: Task Scheduler ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <string.h>
#include <time.h>

#define MAX_TASKS 10

typedef struct {
    char name[50];
    int interval; // in seconds
    time_t last_executed;
} Task;

Task task_list[MAX_TASKS];
int task_count = 0;

void execute_task(Task *task) {
    time_t now = time(NULL);
    if (difftime(now, task->last_executed) >= task->interval) {
        printf("Executing task: %s\n", task->name);
        task->last_executed = now;
    }
}

void add_task(const char *name, int interval) {
    if (task_count >= MAX_TASKS) {
        printf("Task list is full, cannot add more tasks.\n");
        return;
    }
    strncpy(task_list[task_count].name, name, sizeof(task_list[task_count].name) - 1);
    task_list[task_count].name[sizeof(task_list[task_count].name) - 1] = '\0';
    task_list[task_count].interval = interval;
    task_list[task_count].last_executed = 0; // set to 0 to execute immediately
    task_count++;
}

void list_tasks() {
    printf("Scheduled Tasks:\n");
    for (int i = 0; i < task_count; i++) {
        printf("Task %d: %s (Interval: %d seconds)\n", i + 1, task_list[i].name, task_list[i].interval);
    }
}

void signal_handler(int signal) {
    if (signal == SIGINT) {
        printf("\nTerminating the task scheduler...\n");
        exit(0);
    }
}

int main() {
    signal(SIGINT, signal_handler); // Handle CTRL+C to terminate the program
    add_task("Task 1", 2); // Run every 2 seconds
    add_task("Task 2", 5); // Run every 5 seconds
    add_task("Task 3", 7); // Run every 7 seconds
    
    list_tasks();

    while (1) {
        for (int i = 0; i < task_count; i++) {
            execute_task(&task_list[i]);
        }
        sleep(1); // Sleep for 1 second to avoid busy waiting
    }

    return 0;
}