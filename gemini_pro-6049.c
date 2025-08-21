//GEMINI-pro DATASET v1.0 Category: Task Scheduler ; Style: active
#include <stdio.h>
#include <stdlib.h>

#define NUM_TASKS 5

typedef struct {
    int id;
    int arrival_time;
    int execution_time;
} task;

void scheduler(task tasks[], int num_tasks) {
    int current_time = 0;
    int completed_tasks = 0;

    while (completed_tasks < num_tasks) {
        // Find the next task to execute
        int next_task_index = -1;
        for (int i = 0; i < num_tasks; i++) {
            if (tasks[i].arrival_time <= current_time && tasks[i].execution_time > 0) {
                if (next_task_index == -1 || tasks[i].execution_time < tasks[next_task_index].execution_time) {
                    next_task_index = i;
                }
            }
        }

        // If there is no task to execute, wait for one to arrive
        if (next_task_index == -1) {
            current_time++;
            continue;
        }

        // Execute the next task
        tasks[next_task_index].execution_time--;
        current_time++;

        // If the task is completed, mark it as such
        if (tasks[next_task_index].execution_time == 0) {
            completed_tasks++;
        }

        // Print the current state of the scheduler
        printf("Current time: %d\n", current_time);
        for (int i = 0; i < num_tasks; i++) {
            printf("Task %d: %d/%d\n", tasks[i].id, tasks[i].arrival_time, tasks[i].execution_time);
        }
        printf("\n");
    }
}

int main() {
    task tasks[] = {
        {1, 0, 3},
        {2, 2, 6},
        {3, 4, 4},
        {4, 6, 5},
        {5, 8, 2},
    };

    scheduler(tasks, NUM_TASKS);

    return 0;
}