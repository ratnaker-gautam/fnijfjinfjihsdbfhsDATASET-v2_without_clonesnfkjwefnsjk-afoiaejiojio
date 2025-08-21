//Falcon-180B DATASET v1.0 Category: Task Scheduler ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_TASKS 100
#define MAX_PRIORITY 10

typedef struct task {
    char name[50];
    int priority;
    int duration;
    time_t start_time;
    time_t end_time;
    int completed;
} Task;

void add_task(Task *tasks, int num_tasks, char *name, int priority, int duration) {
    int i;
    for (i = 0; i < num_tasks; i++) {
        if (tasks[i].completed) {
            strcpy(tasks[i].name, name);
            tasks[i].priority = priority;
            tasks[i].duration = duration;
            tasks[i].start_time = time(NULL);
            tasks[i].end_time = tasks[i].start_time + duration;
            tasks[i].completed = 0;
            return;
        }
    }
}

void print_tasks(Task *tasks, int num_tasks) {
    int i;
    for (i = 0; i < num_tasks; i++) {
        if (!tasks[i].completed) {
            printf("%s (Priority: %d, Duration: %d seconds)\n", tasks[i].name, tasks[i].priority, tasks[i].duration);
        }
    }
}

void execute_tasks(Task *tasks, int num_tasks) {
    int i;
    for (i = 0; i < num_tasks; i++) {
        if (!tasks[i].completed && tasks[i].start_time <= time(NULL)) {
            tasks[i].completed = 1;
            printf("%s completed at %s.\n", tasks[i].name, ctime(&tasks[i].end_time));
        }
    }
}

int main() {
    Task tasks[MAX_TASKS];
    int num_tasks = 0;

    add_task(tasks, num_tasks, "Task 1", 5, 10);
    add_task(tasks, num_tasks, "Task 2", 3, 5);
    add_task(tasks, num_tasks, "Task 3", 8, 15);

    printf("Current tasks:\n");
    print_tasks(tasks, num_tasks);

    execute_tasks(tasks, num_tasks);

    printf("\nCurrent tasks after execution:\n");
    print_tasks(tasks, num_tasks);

    return 0;
}