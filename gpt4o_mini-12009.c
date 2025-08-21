//GPT-4o-mini DATASET v1.0 Category: Task Scheduler ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <time.h>

#define MAX_TASKS 10

typedef struct {
    char name[50];
    int interval; // in seconds
    time_t next_run_time;
    void (*task_function)();
} Task;

Task task_list[MAX_TASKS];
int task_count = 0;

void hello_task() {
    printf("Hello, this task has been executed at %ld\n", time(NULL));
}

void goodbye_task() {
    printf("Goodbye, this task has been executed at %ld\n", time(NULL));
}

void add_task(const char* name, int interval, void (*task_function)()) {
    if (task_count >= MAX_TASKS) {
        printf("Cannot add more tasks. Maximum limit reached.\n");
        return;
    }
    
    Task new_task;
    strncpy(new_task.name, name, sizeof(new_task.name));
    new_task.interval = interval;
    new_task.next_run_time = time(NULL) + interval; // schedule first run
    new_task.task_function = task_function;

    task_list[task_count++] = new_task;

    printf("Task '%s' added with interval %d seconds.\n", new_task.name, new_task.interval);
}

void run_tasks() {
    time_t current_time = time(NULL);
    for (int i = 0; i < task_count; i++) {
        if (current_time >= task_list[i].next_run_time) {
            task_list[i].task_function();
            task_list[i].next_run_time = current_time + task_list[i].interval; // schedule next run
        }
    }
}

void signal_handler(int signum) {
    if (signum == SIGINT) {
        printf("\nShutting down the task scheduler...\n");
        exit(0);
    }
}

int main() {
    signal(SIGINT, signal_handler);
    
    // Add tasks
    add_task("Hello Task", 2, hello_task);
    add_task("Goodbye Task", 5, goodbye_task);

    printf("Task Scheduler is running. Press Ctrl+C to exit.\n");

    // Scheduling loop
    while (1) {
        run_tasks();
        sleep(1); // Sleep for a second to prevent busy waiting
    }

    return 0;
}