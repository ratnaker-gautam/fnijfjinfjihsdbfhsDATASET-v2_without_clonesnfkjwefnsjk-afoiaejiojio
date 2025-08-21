//GEMINI-pro DATASET v1.0 Category: Greedy Algorithms ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_TASKS 100
#define MAX_DURATION 100

typedef struct task {
    int id;
    int duration;
    int deadline;
} task_t;

int compare_tasks(const void *a, const void *b) {
    task_t *task1 = (task_t *)a;
    task_t *task2 = (task_t *)b;

    return task1->deadline - task2->deadline; // Sort tasks by increasing deadline
}

void generate_tasks(task_t tasks[], int num_tasks) {
    srand(time(NULL));

    for (int i = 0; i < num_tasks; i++) {
        tasks[i].id = i + 1;
        tasks[i].duration = rand() % MAX_DURATION + 1; // Generate random duration between 1 and MAX_DURATION
        tasks[i].deadline = rand() % 100 + 1; // Generate random deadline between 1 and 100
    }
}

int schedule_tasks(task_t tasks[], int num_tasks, int time_available) {
    int scheduled_tasks = 0;
    int current_time = 0;

    // Sort tasks by increasing deadline
    qsort(tasks, num_tasks, sizeof(task_t), compare_tasks);

    for (int i = 0; i < num_tasks; i++) {
        if (current_time + tasks[i].duration <= time_available) {
            // Schedule the task if it can be completed before the deadline
            printf("Scheduled task %d (duration: %d, deadline: %d)\n", tasks[i].id, tasks[i].duration, tasks[i].deadline);
            current_time += tasks[i].duration;
            scheduled_tasks++;
        } else {
            printf("Skipped task %d (deadline: %d)\n", tasks[i].id, tasks[i].deadline);
        }
    }

    return scheduled_tasks;
}

int main() {
    task_t tasks[NUM_TASKS];

    generate_tasks(tasks, NUM_TASKS);
    int scheduled_tasks = schedule_tasks(tasks, NUM_TASKS, 100);

    printf("Total scheduled tasks: %d\n", scheduled_tasks);

    return 0;
}