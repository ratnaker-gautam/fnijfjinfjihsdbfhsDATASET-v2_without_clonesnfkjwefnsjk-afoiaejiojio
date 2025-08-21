//Falcon-180B DATASET v1.0 Category: Task Scheduler ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_TASKS 100
#define MAX_TASK_NAME_LEN 50

typedef struct {
    char name[MAX_TASK_NAME_LEN];
    int interval;
    int next_run_time;
} Task;

void add_task(Task* task_list, int num_tasks, char* name, int interval) {
    int i;
    for (i = 0; i < num_tasks; i++) {
        if (task_list[i].name[0] == '\0') {
            strncpy(task_list[i].name, name, MAX_TASK_NAME_LEN);
            task_list[i].interval = interval;
            task_list[i].next_run_time = time(NULL) + interval;
            return;
        }
    }
    printf("Error: Maximum number of tasks reached.\n");
}

void run_tasks(Task* task_list, int num_tasks) {
    time_t current_time;
    while (1) {
        time(&current_time);
        int i;
        for (i = 0; i < num_tasks; i++) {
            if (task_list[i].name[0]!= '\0' && task_list[i].next_run_time <= current_time) {
                printf("Running task '%s'...\n", task_list[i].name);
                task_list[i].next_run_time = current_time + task_list[i].interval;
            }
        }
        sleep(1);
    }
}

int main() {
    Task task_list[MAX_TASKS];
    int num_tasks = 0;

    add_task(task_list, num_tasks, "Task 1", 5);
    add_task(task_list, num_tasks, "Task 2", 10);
    add_task(task_list, num_tasks, "Task 3", 15);

    run_tasks(task_list, num_tasks);

    return 0;
}