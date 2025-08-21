//Falcon-180B DATASET v1.0 Category: Task Scheduler ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_TASKS 100
#define MAX_PRIORITY 10
#define MAX_NAME_LENGTH 20
#define MAX_EXEC_TIME 100

typedef struct {
    char name[MAX_NAME_LENGTH];
    int priority;
    int exec_time;
    bool completed;
} Task;

void add_task(Task* tasks, int num_tasks, char* name, int priority, int exec_time) {
    for (int i = 0; i < num_tasks; i++) {
        if (!tasks[i].completed) {
            strncpy(tasks[i].name, name, MAX_NAME_LENGTH);
            tasks[i].priority = priority;
            tasks[i].exec_time = exec_time;
            tasks[i].completed = false;
            return;
        }
    }
}

void execute_task(Task* tasks, int num_tasks) {
    for (int i = 0; i < num_tasks; i++) {
        if (!tasks[i].completed) {
            printf("Executing task %s with priority %d\n", tasks[i].name, tasks[i].priority);
            usleep(tasks[i].exec_time * 1000);
            tasks[i].completed = true;
            break;
        }
    }
}

void print_tasks(Task* tasks, int num_tasks) {
    for (int i = 0; i < num_tasks; i++) {
        if (!tasks[i].completed) {
            printf("Task %s with priority %d is pending\n", tasks[i].name, tasks[i].priority);
        } else {
            printf("Task %s with priority %d is completed\n", tasks[i].name, tasks[i].priority);
        }
    }
}

int main() {
    Task tasks[MAX_TASKS];
    int num_tasks = 0;

    add_task(tasks, num_tasks, "Task A", 1, 10);
    add_task(tasks, num_tasks, "Task B", 2, 20);
    add_task(tasks, num_tasks, "Task C", 3, 30);

    execute_task(tasks, num_tasks);

    print_tasks(tasks, num_tasks);

    return 0;
}