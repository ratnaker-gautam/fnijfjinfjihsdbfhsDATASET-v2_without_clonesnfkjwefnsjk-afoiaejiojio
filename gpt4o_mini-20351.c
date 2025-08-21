//GPT-4o-mini DATASET v1.0 Category: Task Scheduler ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <stdbool.h>
#include <time.h>
#include <string.h>

#define MAX_TASKS 10
#define TASK_NAME_LENGTH 50

typedef struct Task {
    char name[TASK_NAME_LENGTH];
    unsigned int interval; // Time interval in seconds
    unsigned int next_run; // Next scheduled run time
    void (*task_function)(); // Task function pointer
} Task;

Task task_list[MAX_TASKS];
int task_count = 0;

void add_task(const char *name, unsigned int interval, void (*function)()) {
    if (task_count < MAX_TASKS) {
        strncpy(task_list[task_count].name, name, TASK_NAME_LENGTH - 1);
        task_list[task_count].name[TASK_NAME_LENGTH - 1] = '\0'; // Ensuring null termination
        task_list[task_count].interval = interval;
        task_list[task_count].next_run = time(NULL) + interval;
        task_list[task_count].task_function = function;
        task_count++;
    } else {
        fprintf(stderr, "Error: Task limit reached. Cannot add more tasks.\n");
    }
}

void execute_tasks() {
    unsigned int current_time = time(NULL);
    for (int i = 0; i < task_count; i++) {
        if (current_time >= task_list[i].next_run) {
            printf("Executing task: %s\n", task_list[i].name);
            task_list[i].task_function();
            task_list[i].next_run = current_time + task_list[i].interval;
        }
    }
}

void task1() {
    printf("Task 1 is running...\n");
}

void task2() {
    printf("Task 2 is running...\n");
}

void handle_sigint(int sig) {
    printf("\nScheduler interrupted. Exiting gracefully...\n");
    exit(0);
}

void start_scheduler() {
    signal(SIGINT, handle_sigint);
    printf("Task Scheduler started, press Ctrl+C to stop.\n");
    
    while (true) {
        execute_tasks();
        sleep(1);
    }
}

int main() {
    add_task("Task 1", 3, task1);
    add_task("Task 2", 5, task2);
    
    start_scheduler();

    return 0;
}