//Falcon2-11B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: light-weight
#include <stdio.h>
#include <time.h>

#define MAX_TASKS 3

typedef struct {
    int task_id;
    int priority;
    int burst_time;
} Task;

Task tasks[MAX_TASKS];
int task_count = 0;

int main() {
    int i;
    int current_time;
    int max_time;

    for (i = 0; i < MAX_TASKS; i++) {
        tasks[i].task_id = i;
        tasks[i].priority = i % 3;
        tasks[i].burst_time = (i + 1) * 10; // 1, 10, 20 seconds
    }

    srand(time(NULL)); // Seed the random number generator

    current_time = 0;
    max_time = 0;

    while (1) {
        int task_id;
        int time_left;

        // Pick a random task from the list
        task_id = rand() % MAX_TASKS;

        // Calculate the time left for the current task
        time_left = tasks[task_id].burst_time - current_time;

        // If the time left is greater than the maximum time left, update it
        if (time_left > max_time) {
            max_time = time_left;
            task_id = rand() % MAX_TASKS;
        }

        // Print out the results
        printf("Task %d is running with %d seconds left\n", task_id, max_time);

        // Update the current time
        current_time += max_time;
    }

    return 0;
}