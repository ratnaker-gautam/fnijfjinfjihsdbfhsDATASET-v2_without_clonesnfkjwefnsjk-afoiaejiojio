//GPT-4o-mini DATASET v1.0 Category: Task Scheduler ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <string.h>
#include <time.h>

#define MAX_TASKS 10
#define TASK_NAME_LENGTH 100

typedef struct Task {
    char name[TASK_NAME_LENGTH];
    int interval; // in seconds
    time_t next_run;
} Task;

Task tasks[MAX_TASKS];
int task_count = 0;

void add_task(const char *name, int interval) {
    if (task_count >= MAX_TASKS) {
        fprintf(stderr, "Error: Maximum number of tasks reached.\n");
        return;
    }
    
    strncpy(tasks[task_count].name, name, TASK_NAME_LENGTH);
    tasks[task_count].interval = interval;
    tasks[task_count].next_run = time(NULL) + interval;
    task_count++;
    printf("Added task: %s, to run every %d seconds.\n", name, interval);
}

void execute_task(const Task *task) {
    printf("Executing task: %s at %s", task->name, ctime(&(task->next_run)));
}

void check_tasks() {
    time_t current_time = time(NULL);
    
    for (int i = 0; i < task_count; i++) {
        if (current_time >= tasks[i].next_run) {
            execute_task(&tasks[i]);
            tasks[i].next_run = current_time + tasks[i].interval; // Update the next run time
        }
    }
}

void signal_handler(int signum) {
    printf("\nCaught signal %d, exiting...\n", signum);
    exit(0);
}

void run_scheduler() {
    while (1) {
        check_tasks();
        sleep(1); // Sleep for a while before checking tasks again
    }
}

int main() {
    signal(SIGINT, signal_handler); // Handle Ctrl+C
    
    add_task("Task A", 3); // Add a task that runs every 3 seconds
    add_task("Task B", 5); // Add a task that runs every 5 seconds
    add_task("Task C", 7); // Add a task that runs every 7 seconds
    
    printf("Starting Task Scheduler...\n");
    run_scheduler();

    return 0;
}