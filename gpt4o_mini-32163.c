//GPT-4o-mini DATASET v1.0 Category: Task Scheduler ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>
#include <string.h>

#define MAX_TASKS 10
#define TASK_NAME_LENGTH 50

typedef struct {
    char name[TASK_NAME_LENGTH];
    int interval; // interval in seconds
    time_t next_run;
} Task;

Task task_list[MAX_TASKS];
int task_count = 0;

void add_task(const char* name, int interval) {
    if (task_count < MAX_TASKS) {
        strncpy(task_list[task_count].name, name, TASK_NAME_LENGTH);
        task_list[task_count].interval = interval;
        task_list[task_count].next_run = time(NULL) + interval;
        task_count++;
        printf("Task '%s' added to schedule, will run every %d seconds.\n", name, interval);
    } else {
        printf("Task list is full! Unable to add task '%s'.\n", name);
    }
}

void remove_task(const char* name) {
    for (int i = 0; i < task_count; i++) {
        if (strcmp(task_list[i].name, name) == 0) {
            printf("Removing task '%s' from schedule.\n", name);
            for (int j = i; j < task_count - 1; j++) {
                task_list[j] = task_list[j + 1];
            }
            task_count--;
            return;
        }
    }
    printf("Task '%s' not found in schedule.\n", name);
}

void execute_tasks() {
    time_t current_time = time(NULL);
    for (int i = 0; i < task_count; i++) {
        if (current_time >= task_list[i].next_run) {
            printf("Executing task '%s'...\n", task_list[i].name);
            task_list[i].next_run = current_time + task_list[i].interval;
        }
    }
}

int main() {
    printf("Welcome to the Lively Task Scheduler! 🎉\n");

    add_task("Task1", 5);
    add_task("Task2", 3);
    add_task("Task3", 8);

    while (1) {
        execute_tasks();
        sleep(1); // Check every second
    }

    return 0;
}