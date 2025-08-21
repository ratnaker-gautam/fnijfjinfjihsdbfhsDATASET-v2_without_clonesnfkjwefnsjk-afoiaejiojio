//MISTRAL-7B DATASET v1.0 Category: Task Scheduler ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TASKS 5

typedef struct Task {
    char name[32];
    int priority;
    int state; // 0: idle, 1: running, 2: completed
} Task;

Task task_queue[MAX_TASKS];
int task_count = 0;

void add_task(char *name, int priority) {
    if (task_count >= MAX_TASKS) {
        printf("Task queue is full.\n");
        return;
    }
    strcpy(task_queue[task_count].name, name);
    task_queue[task_count].priority = priority;
    task_queue[task_count].state = 0;
    task_count++;
}

void remove_task(char *name) {
    for (int i = 0; i < task_count; i++) {
        if (strcmp(task_queue[i].name, name) == 0) {
            task_queue[i].state = 2;
            memmove(&task_queue[i], &task_queue[i+1], (task_count - i - 1) * sizeof(Task));
            task_count--;
            break;
        }
    }
}

void execute_next_task() {
    int i;
    for (i = 0; i < task_count; i++) {
        if (task_queue[i].state == 0 && task_queue[i].priority <= task_queue[task_count-1].priority) {
            task_queue[i].state = 1;
            printf("Executing task %s with priority %d...\n", task_queue[i].name, task_queue[i].priority);
            // Add your task execution logic here
            task_queue[i].state = 2;
            break;
        }
    }
}

int main() {
    add_task("Task1", 3);
    add_task("Task2", 1);
    add_task("Task3", 5);
    add_task("Task4", 2);
    add_task("Task5", 4);

    while (task_count > 0) {
        execute_next_task();
    }

    printf("All tasks have been executed.\n");

    return 0;
}