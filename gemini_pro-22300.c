//GEMINI-pro DATASET v1.0 Category: Task Scheduler ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Task structure
typedef struct task {
    int id;             // Task ID
    int priority;        // Task priority
    int arrival_time;    // Task arrival time
    int execution_time;  // Task execution time
    int remaining_time;  // Remaining execution time
} task;

// Task queue
task* queue[100];
int head = 0, tail = 0;

// Scheduler function
void scheduler() {
    int current_time = 0;
    int running_task = -1;

    while (head != tail) {
        // Get the next task from the queue
        task* next_task = queue[head];
        head = (head + 1) % 100;

        // Check if the next task has arrived
        if (next_task->arrival_time > current_time) {
            // Skip the task
            continue;
        }

        // If no task is running, start running the next task
        if (running_task == -1) {
            running_task = next_task->id;
            next_task->remaining_time = next_task->execution_time;
        }

        // Decrease the remaining time of the running task
        next_task->remaining_time--;

        // Check if the running task has finished
        if (next_task->remaining_time == 0) {
            // Stop running the task
            running_task = -1;

            // Print the task completion message
            printf("Task %d completed at time %d\n", next_task->id, current_time);
        }

        // Increment the current time
        current_time++;
    }
}

// Main function
int main() {
    // Initialize the task queue
    for (int i = 0; i < 100; i++) {
        queue[i] = NULL;
    }

    // Create a few tasks
    task task1 = {1, 10, 0, 5};
    task task2 = {2, 5, 2, 3};
    task task3 = {3, 8, 4, 4};

    // Add the tasks to the queue
    queue[tail] = &task1;
    tail = (tail + 1) % 100;
    queue[tail] = &task2;
    tail = (tail + 1) % 100;
    queue[tail] = &task3;
    tail = (tail + 1) % 100;

    // Start the scheduler
    scheduler();

    return 0;
}