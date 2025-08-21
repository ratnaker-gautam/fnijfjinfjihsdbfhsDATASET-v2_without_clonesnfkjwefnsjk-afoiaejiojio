//Code Llama-13B DATASET v1.0 Category: Task Scheduler ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_TASKS 10

struct task {
    char name[30];
    int duration;
    time_t start_time;
    time_t end_time;
};

struct task_scheduler {
    struct task tasks[MAX_TASKS];
    int num_tasks;
};

void add_task(struct task_scheduler *scheduler, char *name, int duration) {
    struct task *new_task = &scheduler->tasks[scheduler->num_tasks];
    strcpy(new_task->name, name);
    new_task->duration = duration;
    new_task->start_time = time(NULL);
    new_task->end_time = new_task->start_time + new_task->duration;
    scheduler->num_tasks++;
}

void remove_task(struct task_scheduler *scheduler, int index) {
    if (index < 0 || index >= scheduler->num_tasks) {
        return;
    }
    scheduler->tasks[index] = scheduler->tasks[scheduler->num_tasks - 1];
    scheduler->num_tasks--;
}

void print_task_schedule(struct task_scheduler *scheduler) {
    for (int i = 0; i < scheduler->num_tasks; i++) {
        struct task *task = &scheduler->tasks[i];
        printf("%s (%d): %ld - %ld\n", task->name, task->duration, task->start_time, task->end_time);
    }
}

int main() {
    struct task_scheduler scheduler;
    scheduler.num_tasks = 0;

    add_task(&scheduler, "Task 1", 5);
    add_task(&scheduler, "Task 2", 10);
    add_task(&scheduler, "Task 3", 15);
    add_task(&scheduler, "Task 4", 20);

    print_task_schedule(&scheduler);

    remove_task(&scheduler, 2);

    print_task_schedule(&scheduler);

    return 0;
}