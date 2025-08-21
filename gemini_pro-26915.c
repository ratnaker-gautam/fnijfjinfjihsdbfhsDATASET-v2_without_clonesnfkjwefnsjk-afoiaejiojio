//GEMINI-pro DATASET v1.0 Category: Greedy Algorithms ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of tasks
#define MAX_TASKS 100

// Define the task structure
typedef struct task {
    int arrival_time;
    int burst_time;
    int priority;
} task;

// Define the comparison function for sorting tasks
int compare_tasks(const void *a, const void *b) {
    const task *task1 = (const task *)a;
    const task *task2 = (const task *)b;
    return task1->arrival_time - task2->arrival_time;
}

// Function to find the minimum arrival time of all tasks
int find_min_arrival_time(task tasks[], int num_tasks) {
    int min_arrival_time = tasks[0].arrival_time;
    for (int i = 1; i < num_tasks; i++) {
        if (tasks[i].arrival_time < min_arrival_time) {
            min_arrival_time = tasks[i].arrival_time;
        }
    }
    return min_arrival_time;
}

// Function to find the maximum burst time of all tasks
int find_max_burst_time(task tasks[], int num_tasks) {
    int max_burst_time = tasks[0].burst_time;
    for (int i = 1; i < num_tasks; i++) {
        if (tasks[i].burst_time > max_burst_time) {
            max_burst_time = tasks[i].burst_time;
        }
    }
    return max_burst_time;
}

// Function to schedule tasks using the Shortest Job First (SJF) algorithm
void schedule_tasks_sjf(task tasks[], int num_tasks) {
    // Sort the tasks in ascending order of arrival time
    qsort(tasks, num_tasks, sizeof(task), compare_tasks);

    // Initialize the current time to the minimum arrival time of all tasks
    int current_time = find_min_arrival_time(tasks, num_tasks);

    // Initialize the completion times of all tasks to -1
    int completion_times[num_tasks];
    for (int i = 0; i < num_tasks; i++) {
        completion_times[i] = -1;
    }

    // Iterate over the tasks
    for (int i = 0; i < num_tasks; i++) {
        // Find the task with the shortest burst time that has arrived by the current time
        int shortest_burst_time = -1;
        int shortest_burst_time_task_index = -1;
        for (int j = 0; j < num_tasks; j++) {
            if (tasks[j].arrival_time <= current_time && (completion_times[j] == -1) && (tasks[j].burst_time < shortest_burst_time || shortest_burst_time == -1)) {
                shortest_burst_time = tasks[j].burst_time;
                shortest_burst_time_task_index = j;
            }
        }

        // If there is no task that has arrived by the current time, then wait until the next task arrives
        if (shortest_burst_time_task_index == -1) {
            current_time = find_min_arrival_time(tasks, num_tasks);
            continue;
        }

        // Execute the task with the shortest burst time
        completion_times[shortest_burst_time_task_index] = current_time + tasks[shortest_burst_time_task_index].burst_time;
        current_time += tasks[shortest_burst_time_task_index].burst_time;
    }

    // Print the completion times of all tasks
    printf("Completion Times:");
    for (int i = 0; i < num_tasks; i++) {
        printf(" %d", completion_times[i]);
    }
    printf("\n");
}

// Function to schedule tasks using the Priority Scheduling algorithm
void schedule_tasks_priority(task tasks[], int num_tasks) {
    // Sort the tasks in descending order of priority
    qsort(tasks, num_tasks, sizeof(task), compare_tasks);

    // Initialize the current time to the minimum arrival time of all tasks
    int current_time = find_min_arrival_time(tasks, num_tasks);

    // Initialize the completion times of all tasks to -1
    int completion_times[num_tasks];
    for (int i = 0; i < num_tasks; i++) {
        completion_times[i] = -1;
    }

    // Iterate over the tasks
    for (int i = 0; i < num_tasks; i++) {
        // Find the task with the highest priority that has arrived by the current time
        int highest_priority = -1;
        int highest_priority_task_index = -1;
        for (int j = 0; j < num_tasks; j++) {
            if (tasks[j].arrival_time <= current_time && (completion_times[j] == -1) && (tasks[j].priority > highest_priority || highest_priority == -1)) {
                highest_priority = tasks[j].priority;
                highest_priority_task_index = j;
            }
        }

        // If there is no task that has arrived by the current time, then wait until the next task arrives
        if (highest_priority_task_index == -1) {
            current_time = find_min_arrival_time(tasks, num_tasks);
            continue;
        }

        // Execute the task with the highest priority
        completion_times[highest_priority_task_index] = current_time + tasks[highest_priority_task_index].burst_time;
        current_time += tasks[highest_priority_task_index].burst_time;
    }

    // Print the completion times of all tasks
    printf("Completion Times:");
    for (int i = 0; i < num_tasks; i++) {
        printf(" %d", completion_times[i]);
    }
    printf("\n");
}

// Main function
int main() {
    // Initialize the tasks
    task tasks[] = {
        {0, 5, 1},
        {1, 3, 2},
        {2, 4, 3},
        {4, 2, 4},
        {6, 1, 5}
    };
    int num_tasks = sizeof(tasks) / sizeof(tasks[0]);

    // Schedule the tasks using the SJF algorithm
    printf("SJF Scheduling:\n");
    schedule_tasks_sjf(tasks, num_tasks);

    // Schedule the tasks using the Priority Scheduling algorithm
    printf("Priority Scheduling:\n");
    schedule_tasks_priority(tasks, num_tasks);

    return 0;
}