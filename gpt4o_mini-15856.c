//GPT-4o-mini DATASET v1.0 Category: Task Scheduler ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <pthread.h>
#include <semaphore.h>
#include <time.h>

#define MAX_TASKS 10
#define TASK_NAME_LEN 30
#define TASK_INTERVAL_SEC 2

typedef struct {
    char name[TASK_NAME_LEN];
    void (*task_function)();
    int interval;
} Task;

Task task_list[MAX_TASKS];
int task_count = 0;

void add_task(const char *name, void (*func)(), int interval) {
    if (task_count < MAX_TASKS) {
        strncpy(task_list[task_count].name, name, TASK_NAME_LEN);
        task_list[task_count].task_function = func;
        task_list[task_count].interval = interval;
        task_count++;
    } else {
        printf("Task list is full!\n");
    }
}

void execute_task(Task task) {
    printf("Executing Task: %s\n", task.name);
    task.task_function();
}

void task1() {
    printf("Task 1: Performing a time-consuming operation...\n");
    sleep(1);
    printf("Task 1: Operation completed.\n");
}

void task2() {
    printf("Task 2: Collecting system information...\n");
    sleep(2);
    printf("Task 2: Information collected.\n");
}

void task3() {
    printf("Task 3: Processing data...\n");
    sleep(1);
    printf("Task 3: Data processed.\n");
}

void scheduler() {
    while (1) {
        time_t start = time(NULL);
        
        for (int i = 0; i < task_count; i++) {
            Task task = task_list[i];
            execute_task(task);
            sleep(TASK_INTERVAL_SEC);
        }

        time_t end = time(NULL);
        printf("Scheduler completed cycle in %ld seconds\n", end - start);
    }
}

void display_tasks() {
    printf("Current scheduled tasks:\n");
    for (int i = 0; i < task_count; i++) {
        printf("Task %d: %s (Interval: %d sec)\n", i + 1, task_list[i].name, task_list[i].interval);
    }
}

int main() {
    add_task("Data Backup", task1, TASK_INTERVAL_SEC);
    add_task("System Check", task2, TASK_INTERVAL_SEC);
    add_task("Data Cleanup", task3, TASK_INTERVAL_SEC);
    
    display_tasks();
    scheduler(); // This will run indefinitely as it is a simple demonstration

    return 0; // To maintain control flow consistency
}