//Falcon-180B DATASET v1.0 Category: Task Scheduler ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define a task structure
typedef struct task {
    char name[50];
    time_t start_time;
    time_t end_time;
    int priority;
} Task;

// Compare two tasks based on their start times
int compare_tasks(const void *a, const void *b) {
    const Task *task1 = (const Task *)a;
    const Task *task2 = (const Task *)b;

    if (task1->start_time < task2->start_time) {
        return -1;
    } else if (task1->start_time > task2->start_time) {
        return 1;
    } else {
        return 0;
    }
}

// Print a task
void print_task(const Task *task) {
    printf("Task: %s\n", task->name);
    printf("Start time: %s\n", ctime(&task->start_time));
    printf("End time: %s\n", ctime(&task->end_time));
    printf("Priority: %d\n\n", task->priority);
}

// Run a task
void run_task(const Task *task) {
    printf("Running task: %s\n", task->name);
}

// Main function
int main() {
    // Initialize random seed
    srand(time(NULL));

    // Define tasks
    Task tasks[] = {
        {"Gather supplies", 0, 3600, rand() % 10 + 1},
        {"Repair shelter", 3600, 7200, rand() % 10 + 1},
        {"Scout for survivors", 7200, 10800, rand() % 10 + 1},
        {"Cook food", 10800, 14400, rand() % 10 + 1},
        {"Rest", 14400, 18000, rand() % 10 + 1}
    };

    // Sort tasks by start time
    qsort(tasks, sizeof(tasks) / sizeof(Task), sizeof(Task), compare_tasks);

    // Run tasks
    for (int i = 0; i < sizeof(tasks) / sizeof(Task); i++) {
        Task current_task = tasks[i];
        printf("Starting task: %s\n", current_task.name);
        run_task(&current_task);
    }

    return 0;
}