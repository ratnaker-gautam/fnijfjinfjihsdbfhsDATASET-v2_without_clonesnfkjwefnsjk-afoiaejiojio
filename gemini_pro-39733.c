//GEMINI-pro DATASET v1.0 Category: Task Scheduler ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <time.h>
#include <string.h>

#define MAX_TASKS 10

typedef struct task {
    char *name;
    int priority;
    int interval;
    int remaining_interval;
    int running_time;
    int start_time;
    int end_time;
} task_t;

task_t tasks[MAX_TASKS];
int num_tasks = 0;

void add_task(char *name, int priority, int interval) {
    if (num_tasks == MAX_TASKS) {
        fprintf(stderr, "Error: Too many tasks\n");
        return;
    }

    task_t *task = &tasks[num_tasks++];
    task->name = strdup(name);
    task->priority = priority;
    task->interval = interval;
    task->remaining_interval = interval;
    task->running_time = 0;
    task->start_time = 0;
    task->end_time = 0;
}

void print_tasks() {
    for (int i = 0; i < num_tasks; i++) {
        task_t *task = &tasks[i];
        printf("%s: %d, %d, %d, %d, %d, %d\n",
                task->name, task->priority, task->interval, task->remaining_interval,
                task->running_time, task->start_time, task->end_time);
    }
}

void run_scheduler() {
    while (1) 
    {
        // Find the task with the highest priority that is ready to run
        task_t *task = NULL;
        int highest_priority = -1;
        int shortest_remaining_interval = -1;
        for (int i = 0; i < num_tasks; i++) 
        {
            task_t *t = &tasks[i];
            if (t->running_time == 0 && t->remaining_interval > 0) 
            {
                if (t->priority > highest_priority) 
                {
                    task = t;
                    highest_priority = t->priority;
                    shortest_remaining_interval = t->remaining_interval;
                } 
                else if (t->priority == highest_priority && t->remaining_interval < shortest_remaining_interval) 
                {
                    task = t;
                    shortest_remaining_interval = t->remaining_interval;
                }
            }
        }

        // If no task is ready to run, then wait for a second
        if (task == NULL) 
        {
            sleep(1);
            continue;
        }

        // Run the task
        task->running_time = task->interval;
        task->start_time = time(NULL);
        task->remaining_interval = 0;
        printf("Running task %s\n", task->name);
        for (int i = 0; i < task->interval; i++) 
        {
            sleep(1);
            task->running_time--;
        }
        task->end_time = time(NULL);
        printf("Finished task %s\n", task->name);
    }
}

int main() 
{
    // Add some tasks
    add_task("Task 1", 1, 5);
    add_task("Task 2", 2, 4);
    add_task("Task 3", 3, 3);
    add_task("Task 4", 4, 2);
    add_task("Task 5", 5, 1);

    // Print the tasks
    print_tasks();

    // Run the scheduler
    run_scheduler();

    return 0;
}