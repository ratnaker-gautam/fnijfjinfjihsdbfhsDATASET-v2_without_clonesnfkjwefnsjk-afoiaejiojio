//GEMINI-pro DATASET v1.0 Category: Task Scheduler ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>

// Define the task structure
typedef struct task {
    int id;             // Task ID
    int arrival_time;   // Arrival time
    int burst_time;     // Burst time
    int remaining_time; // Remaining time
    int priority;       // Priority
} task;

// Compare two tasks based on their priority
int compare_tasks(const void *a, const void *b) {
    task *task1 = (task *)a;
    task *task2 = (task *)b;
    return task1->priority - task2->priority;
}

// Simulate the execution of tasks using a time-driven scheduler
void schedule_tasks(task *tasks, int num_tasks) {
    // Initialize the time to 0
    int time = 0;

    // Sort the tasks based on their priority
    qsort(tasks, num_tasks, sizeof(task), compare_tasks);

    // Create an array to store the tasks that are ready to execute
    task *ready_queue[num_tasks];
    int num_ready = 0;

    // Simulate the execution of tasks
    while (num_ready < num_tasks || time < tasks[num_ready].arrival_time) {
        // Check if any tasks have arrived
        while (num_ready < num_tasks && tasks[num_ready].arrival_time <= time) {
            ready_queue[num_ready] = &tasks[num_ready];
            num_ready++;
        }

        // If there are no ready tasks, advance the time
        if (num_ready == 0) {
            time++;
            continue;
        }

        // Sort the ready queue based on their remaining time
        qsort(ready_queue, num_ready, sizeof(task *), compare_tasks);

        // Execute the task with the shortest remaining time
        task *task = ready_queue[0];
        task->remaining_time--;

        // If the task is completed, remove it from the ready queue
        if (task->remaining_time == 0) {
            for (int i = 0; i < num_ready; i++) {
                if (ready_queue[i] == task) {
                    for (int j = i; j < num_ready - 1; j++) {
                        ready_queue[j] = ready_queue[j + 1];
                    }
                    num_ready--;
                    break;
                }
            }
        }

        // Advance the time
        time++;
    }

    // Print the execution order of the tasks
    printf("Execution order: ");
    for (int i = 0; i < num_tasks; i++) {
        printf("%d ", tasks[i].id);
    }
    printf("\n");
}

int main() {
    // Define the tasks
    task tasks[] = {
        {1, 0, 5, 5, 1},
        {2, 1, 3, 3, 2},
        {3, 2, 4, 4, 3},
        {4, 3, 2, 2, 4},
        {5, 4, 1, 1, 5},
    };

    // Schedule the tasks
    schedule_tasks(tasks, sizeof(tasks) / sizeof(task));

    return 0;
}