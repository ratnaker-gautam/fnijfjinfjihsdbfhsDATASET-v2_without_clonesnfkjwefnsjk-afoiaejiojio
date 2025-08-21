//Falcon-180B DATASET v1.0 Category: Task Scheduler ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>

// Struct to hold task information
typedef struct {
    char name[20];
    int priority;
    int duration;
    int start_time;
    int end_time;
} Task;

// Function to compare tasks based on priority
int compare(const void *a, const void *b) {
    Task *task_a = (Task *)a;
    Task *task_b = (Task *)b;

    if (task_a->priority > task_b->priority) {
        return -1;
    } else if (task_a->priority < task_b->priority) {
        return 1;
    } else {
        return 0;
    }
}

// Function to schedule tasks
void schedule(Task tasks[], int num_tasks) {
    // Sort tasks based on priority
    qsort(tasks, num_tasks, sizeof(Task), compare);

    // Schedule tasks
    for (int i = 0; i < num_tasks; i++) {
        printf("Scheduling task %s with priority %d\n", tasks[i].name, tasks[i].priority);

        // Check if task can be scheduled
        if (tasks[i].start_time <= tasks[i].end_time) {
            printf("Task %s scheduled to run from %d to %d\n", tasks[i].name, tasks[i].start_time, tasks[i].end_time);
        } else {
            printf("Task %s cannot be scheduled\n", tasks[i].name);
        }
    }
}

int main() {
    // Initialize tasks
    Task tasks[] = {
        {"Task A", 3, 5, 0, 10},
        {"Task B", 1, 2, 0, 8},
        {"Task C", 2, 3, 8, 15},
        {"Task D", 4, 1, 5, 7}
    };

    // Schedule tasks
    schedule(tasks, 4);

    return 0;
}