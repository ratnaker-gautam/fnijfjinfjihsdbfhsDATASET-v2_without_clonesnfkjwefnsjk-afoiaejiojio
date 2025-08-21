//GEMINI-pro DATASET v1.0 Category: Task Scheduler ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include <string.h>
#include <time.h>

#define NUM_TASKS 10

typedef struct {
    uint64_t id;
    char *name;
    uint64_t arrival_time;
    uint64_t duration;
    uint64_t remaining_time;
    bool completed;
} task_t;

task_t tasks[NUM_TASKS];

void print_tasks(task_t *tasks, uint64_t num_tasks) {
    printf("Tasks:\n");
    for (uint64_t i = 0; i < num_tasks; i++) {
        printf("  Task %lu: %s, arrival time: %lu, duration: %lu, remaining time: %lu, completed: %s\n",
               tasks[i].id, tasks[i].name, tasks[i].arrival_time, tasks[i].duration, tasks[i].remaining_time, tasks[i].completed ? "true" : "false");
    }
}

int compare_tasks_by_arrival_time(const void *a, const void *b) {
    const task_t *task_a = (const task_t *)a;
    const task_t *task_b = (const task_t *)b;
    return task_a->arrival_time - task_b->arrival_time;
}

int main(void) {
    // Initialize tasks
    for (uint64_t i = 0; i < NUM_TASKS; i++) {
        tasks[i].id = i;
        tasks[i].name = malloc(16);
        sprintf(tasks[i].name, "Task %lu", i);
        tasks[i].arrival_time = rand() % 100;
        tasks[i].duration = rand() % 100;
        tasks[i].remaining_time = tasks[i].duration;
        tasks[i].completed = false;
    }

    // Sort tasks by arrival time
    qsort(tasks, NUM_TASKS, sizeof(task_t), compare_tasks_by_arrival_time);

    // Initialize scheduler
    uint64_t current_time = 0;
    uint64_t num_completed_tasks = 0;

    // Run scheduler
    while (num_completed_tasks < NUM_TASKS) {
        // Find the first task that has arrived and is not completed
        uint64_t next_task_index = -1;
        for (uint64_t i = 0; i < NUM_TASKS; i++) {
            if (tasks[i].arrival_time <= current_time && !tasks[i].completed) {
                next_task_index = i;
                break;
            }
        }

        // If no task has arrived, wait for one to arrive
        if (next_task_index == -1) {
            current_time++;
            continue;
        }

        // Run the next task
        task_t *next_task = &tasks[next_task_index];
        printf("Running task %lu: %s\n", next_task->id, next_task->name);
        next_task->remaining_time--;
        current_time++;

        // If the task is completed, mark it as completed and increment the number of completed tasks
        if (next_task->remaining_time == 0) {
            next_task->completed = true;
            num_completed_tasks++;
        }
    }

    // Print the final state of the tasks
    print_tasks(tasks, NUM_TASKS);

    return 0;
}