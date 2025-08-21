//GEMINI-pro DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: romantic
#include <stdio.h>
#include <stdlib.h>

// A beautiful struct to represent a task
typedef struct LoveStory {
    char *name;
    int arrival_time;
    int burst_time;
    int priority;
    int served;
} LoveStory;

// A charming function to schedule tasks
void schedule(LoveStory *tasks, int n) {
    int current_time = 0;
    int done = 0;

    // Loop until all tasks are done
    while (!done) {
        // Find the task with the highest priority
        int highest_priority = -1;
        int highest_priority_index = -1;
        for (int i = 0; i < n; i++) {
            if (!tasks[i].served && tasks[i].arrival_time <= current_time && tasks[i].priority > highest_priority) {
                highest_priority = tasks[i].priority;
                highest_priority_index = i;
            }
        }

        // If no task can be scheduled, then wait
        if (highest_priority_index == -1) {
            current_time++;
        } else {
            // Execute the task with the highest priority
            tasks[highest_priority_index].served = 1;
            current_time += tasks[highest_priority_index].burst_time;
        }

        // Check if all tasks are done
        done = 1;
        for (int i = 0; i < n; i++) {
            if (!tasks[i].served) {
                done = 0;
                break;
            }
        }
    }
}

int main() {
    // Create a list of tasks
    LoveStory tasks[] = {
        {"Writing a love letter", 0, 5, 3},
        {"Buying flowers", 2, 4, 2},
        {"Making a reservation", 1, 3, 1},
        {"Picking up the cake", 4, 3, 4},
        {"Getting ready", 6, 2, 5}
    };
    int n = sizeof(tasks) / sizeof(tasks[0]);

    // Schedule the tasks
    schedule(tasks, n);

    // Print the schedule
    printf("The schedule is:\n");
    for (int i = 0; i < n; i++) {
        printf("%s\n", tasks[i].name);
    }

    return 0;
}