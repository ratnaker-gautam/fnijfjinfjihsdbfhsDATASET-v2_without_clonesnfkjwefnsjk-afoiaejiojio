//GEMINI-pro DATASET v1.0 Category: Greedy Algorithms ; Style: real-life
#include <stdio.h>
#include <stdlib.h>

// Structure to represent a task.
struct task {
    int id;             // Task ID
    int arrival_time;   // Arrival time of the task
    int execution_time; // Execution time of the task
    int priority;       // Priority of the task
};

// Function to compare two tasks based on their priorities.
int compare_tasks(const void *a, const void *b) {
    const struct task *task1 = (const struct task *)a;
    const struct task *task2 = (const struct task *)b;

    return task1->priority - task2->priority;
}

// Function to schedule tasks using the greedy algorithm.
void schedule_tasks(struct task tasks[], int n) {
    // Sort the tasks based on their priorities.
    qsort(tasks, n, sizeof(struct task), compare_tasks);

    // Initialize the current time to 0.
    int current_time = 0;

    // Schedule the tasks in the order of their priorities.
    for (int i = 0; i < n; i++) {
        // If the current time is less than the arrival time of the task,
        // then wait until the arrival time of the task.
        if (current_time < tasks[i].arrival_time) {
            current_time = tasks[i].arrival_time;
        }

        // Execute the task.
        current_time += tasks[i].execution_time;

        // Print the task details.
        printf("Task %d: Execution time = %d, Finished at time = %d\n", tasks[i].id, tasks[i].execution_time, current_time);
    }
}

// Driver code.
int main() {
    // Create an array of tasks.
    struct task tasks[] = {
        {1, 0, 5, 3},
        {2, 2, 2, 2},
        {3, 1, 6, 1},
        {4, 4, 4, 4},
        {5, 5, 3, 5},
    };

    // Number of tasks.
    int n = sizeof(tasks) / sizeof(tasks[0]);

    // Schedule the tasks.
    schedule_tasks(tasks, n);

    return 0;
}