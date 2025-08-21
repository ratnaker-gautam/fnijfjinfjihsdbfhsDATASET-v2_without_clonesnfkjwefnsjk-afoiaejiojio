//GEMINI-pro DATASET v1.0 Category: Task Scheduler ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_TASKS 100
#define TASK_NAME_LENGTH 32

typedef struct {
    char name[TASK_NAME_LENGTH];
    int priority;
    int remaining_time;
} task_t;

task_t tasks[MAX_TASKS];
int num_tasks = 0;

void create_task(char *name, int priority, int remaining_time) {
    strcpy(tasks[num_tasks].name, name);
    tasks[num_tasks].priority = priority;
    tasks[num_tasks].remaining_time = remaining_time;
    num_tasks++;
}

void print_tasks() {
    for (int i = 0; i < num_tasks; i++) {
        printf("%s %d %d\n", tasks[i].name, tasks[i].priority, tasks[i].remaining_time);
    }
}

void schedule_tasks() {
    while (num_tasks > 0) {
        int highest_priority = -1;
        int highest_priority_index = -1;
        for (int i = 0; i < num_tasks; i++) {
            if (tasks[i].priority > highest_priority) {
                highest_priority = tasks[i].priority;
                highest_priority_index = i;
            }
        }

        tasks[highest_priority_index].remaining_time--;
        if (tasks[highest_priority_index].remaining_time <= 0) {
            printf("%s completed\n", tasks[highest_priority_index].name);
            for (int i = highest_priority_index; i < num_tasks - 1; i++) {
                tasks[i] = tasks[i + 1];
            }
            num_tasks--;
        }
    }
}

int main() {
    printf("Creating 5 tasks...\n");
    create_task("Task 1", 1, 10);
    create_task("Task 2", 2, 5);
    create_task("Task 3", 3, 15);
    create_task("Task 4", 4, 12);
    create_task("Task 5", 5, 20);

    printf("Printing tasks...\n");
    print_tasks();

    printf("Scheduling tasks...\n");
    schedule_tasks();

    printf("All tasks completed\n");

    return 0;
}