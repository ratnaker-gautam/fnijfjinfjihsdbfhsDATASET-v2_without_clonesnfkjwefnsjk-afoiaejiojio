//Code Llama-13B DATASET v1.0 Category: Task Scheduler ; Style: imaginative
// C Task Scheduler Example Program

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Structure to store task information
struct Task {
    char name[20];
    time_t start_time;
    time_t end_time;
    int duration;
};

// Function to add a task to the task list
void addTask(struct Task tasks[], int *task_count, char *name, time_t start_time, time_t end_time) {
    // Check if the task list is full
    if (*task_count == 20) {
        printf("Task list is full. Cannot add more tasks.\n");
        return;
    }

    // Add the task to the list
    strcpy(tasks[*task_count].name, name);
    tasks[*task_count].start_time = start_time;
    tasks[*task_count].end_time = end_time;
    tasks[*task_count].duration = end_time - start_time;
    (*task_count)++;
}

// Function to print the task list
void printTaskList(struct Task tasks[], int task_count) {
    // Print the task list
    printf("Task List:\n");
    for (int i = 0; i < task_count; i++) {
        printf("  %s: %d - %d (%d minutes)\n", tasks[i].name, tasks[i].start_time, tasks[i].end_time, tasks[i].duration);
    }
}

// Function to execute a task
void executeTask(struct Task task) {
    // Print the task name and start time
    printf("%s: %d - ", task.name, task.start_time);

    // Sleep for the task duration
    sleep(task.duration * 60);

    // Print the task end time
    printf("%d\n", task.end_time);
}

int main() {
    // Initialize the task list
    struct Task tasks[20];
    int task_count = 0;

    // Add some tasks to the list
    addTask(tasks, &task_count, "Task 1", 1000, 1100);
    addTask(tasks, &task_count, "Task 2", 1200, 1300);
    addTask(tasks, &task_count, "Task 3", 1400, 1500);
    addTask(tasks, &task_count, "Task 4", 1600, 1700);

    // Print the task list
    printTaskList(tasks, task_count);

    // Execute the tasks
    for (int i = 0; i < task_count; i++) {
        executeTask(tasks[i]);
    }

    return 0;
}