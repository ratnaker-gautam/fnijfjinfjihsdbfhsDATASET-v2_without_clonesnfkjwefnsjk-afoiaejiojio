//GEMINI-pro DATASET v1.0 Category: Task Scheduler ; Style: brave
// Brave C Task Scheduler

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_TASKS 100

typedef struct task {
    int id;
    int arrival_time;
    int execution_time;
    int priority;
    int state; // 0: not started, 1: running, 2: completed
} task_t;

task_t tasks[MAX_TASKS];
int num_tasks = 0;

int compare_tasks(const void *a, const void *b) {
    task_t *task1 = (task_t *)a;
    task_t *task2 = (task_t *)b;

    if (task1->arrival_time == task2->arrival_time) {
        return task1->priority - task2->priority;
    }

    return task1->arrival_time - task2->arrival_time;
}

void schedule_tasks() {
    int current_time = 0;
    int running_task = -1;

    while (num_tasks > 0) {
        // Find the highest priority task that has arrived
        int next_task = -1;
        for (int i = 0; i < num_tasks; i++) {
            if (tasks[i].state == 0 && tasks[i].arrival_time <= current_time) {
                if (next_task == -1 || tasks[i].priority > tasks[next_task].priority) {
                    next_task = i;
                }
            }
        }

        // If there is no task to run, advance the time
        if (next_task == -1) {
            current_time++;
            continue;
        }

        // Start running the next task
        tasks[next_task].state = 1;
        running_task = next_task;
        current_time += tasks[next_task].execution_time;

        // Mark the task as completed
        tasks[next_task].state = 2;
        num_tasks--;
    }
}

int main() {
    // Generate tasks with random arrival times, execution times, and priorities
    srand(time(NULL));
    for (int i = 0; i < MAX_TASKS; i++) {
        tasks[i].id = i;
        tasks[i].arrival_time = rand() % 100;
        tasks[i].execution_time = rand() % 10 + 1;
        tasks[i].priority = rand() % 10;
        tasks[i].state = 0;
    }

    // Sort tasks by arrival time and priority
    qsort(tasks, MAX_TASKS, sizeof(task_t), compare_tasks);

    // Schedule the tasks
    schedule_tasks();

    // Print the tasks and their completion times
    printf("Task ID  Arrival Time  Execution Time  Priority  Completion Time\n");
    for (int i = 0; i < MAX_TASKS; i++) {
        printf("%d  %d  %d  %d  %d\n", tasks[i].id, tasks[i].arrival_time, tasks[i].execution_time, tasks[i].priority, tasks[i].state);
    }

    return 0;
}