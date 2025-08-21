//GEMINI-pro DATASET v1.0 Category: Task Scheduler ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>
#include <sys/time.h>

#define MAX_TASKS 100

typedef struct task {
    int id;
    int priority;
    int arrival_time;
    int burst_time;
    int remaining_time;
    int completed;
} task;


int compare_tasks(const void *a, const void *b) {
    task *task1 = (task *)a;
    task *task2 = (task *)b;
    return task1->priority - task2->priority;
}


int main() {
    srand(time(NULL));

    // Create a set of tasks
    task tasks[MAX_TASKS];
    for (int i = 0; i < MAX_TASKS; i++) {
        tasks[i].id = i + 1;
        tasks[i].priority = rand() % 10 + 1;
        tasks[i].arrival_time = rand() % 10;
        tasks[i].burst_time = rand() % 10 + 1;
        tasks[i].remaining_time = tasks[i].burst_time;
        tasks[i].completed = 0;
    }

    // Sort the tasks by priority
    qsort(tasks, MAX_TASKS, sizeof(task), compare_tasks);

    // Create a priority queue to store the tasks
    int queue[MAX_TASKS];
    int queue_size = 0;

    // Initialize the current time
    int current_time = 0;

    // Run the scheduler
    while (queue_size > 0 || current_time < MAX_TASKS) {
        // Add tasks to the queue that have arrived
        for (int i = 0; i < MAX_TASKS; i++) {
            if (tasks[i].arrival_time <= current_time && tasks[i].completed == 0) {
                queue[queue_size] = i;
                queue_size++;
            }
        }

        // Sort the queue by priority
        qsort(queue, queue_size, sizeof(int), compare_tasks);

        // Run the task at the front of the queue
        int task_id = queue[0];
        tasks[task_id].remaining_time--;
        if (tasks[task_id].remaining_time == 0) {
            tasks[task_id].completed = 1;
            queue_size--;
            for (int i = 0; i < queue_size; i++) {
                queue[i] = queue[i + 1];
            }
        }

        // Increment the current time
        current_time++;
    }

    // Print the results
    printf("Task ID\tPriority\tArrival Time\tBurst Time\tCompletion Time\n");
    for (int i = 0; i < MAX_TASKS; i++) {
        printf("%d\t\t%d\t\t%d\t\t%d\t\t%d\n", tasks[i].id, tasks[i].priority, tasks[i].arrival_time, tasks[i].burst_time, tasks[i].arrival_time + tasks[i].burst_time);
    }

    return 0;
}