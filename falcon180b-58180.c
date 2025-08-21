//Falcon-180B DATASET v1.0 Category: Task Scheduler ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_TASKS 100
#define MAX_TASK_SIZE 100

struct task {
    char name[MAX_TASK_SIZE];
    int priority;
    int duration;
    int start_time;
    int end_time;
};

void add_task(struct task *tasks, int num_tasks, char *name, int priority, int duration) {
    for (int i = 0; i < num_tasks; i++) {
        if (tasks[i].name[0] == '\0') {
            strcpy(tasks[i].name, name);
            tasks[i].priority = priority;
            tasks[i].duration = duration;
            tasks[i].start_time = 0;
            tasks[i].end_time = 0;
            return;
        }
    }
    printf("Error: Task list is full\n");
}

void schedule_tasks(struct task *tasks, int num_tasks) {
    for (int i = 0; i < num_tasks; i++) {
        if (tasks[i].start_time == 0) {
            tasks[i].start_time = time(NULL);
            tasks[i].end_time = tasks[i].start_time + tasks[i].duration;
        }
    }
}

void print_tasks(struct task *tasks, int num_tasks) {
    for (int i = 0; i < num_tasks; i++) {
        if (tasks[i].name[0]!= '\0') {
            printf("%s: Priority %d, Duration %d, Start Time %d, End Time %d\n", tasks[i].name, tasks[i].priority, tasks[i].duration, tasks[i].start_time, tasks[i].end_time);
        }
    }
}

int main() {
    struct task tasks[MAX_TASKS];
    int num_tasks = 0;

    add_task(tasks, num_tasks, "Task 1", 1, 10);
    add_task(tasks, num_tasks, "Task 2", 2, 20);
    add_task(tasks, num_tasks, "Task 3", 3, 30);

    schedule_tasks(tasks, num_tasks);

    printf("Task List:\n");
    print_tasks(tasks, num_tasks);

    return 0;
}