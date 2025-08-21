//LLAMA2-13B DATASET v1.0 Category: Task Scheduler ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_TASKS 10
#define MAX_DESCRIPTION_LENGTH 50

// Structure to store a task
typedef struct {
    char name[50]; // Task name
    char description[50]; // Task description
    time_t start_time; // Start time of the task
    time_t end_time; // End time of the task
    int priority; // Priority of the task (1-5)
} task_t;

// Array to store tasks
task_t tasks[MAX_TASKS];

// Function to print the tasks
void print_tasks(void);

// Function to add a task
void add_task(char *name, char *description, time_t start_time, time_t end_time, int priority);

// Function to remove a task
void remove_task(int index);

// Function to execute a task
void execute_task(int index);

int main(void) {
    // Initialize the tasks array
    for (int i = 0; i < MAX_TASKS; i++) {
        tasks[i].name[0] = '\0';
        tasks[i].description[0] = '\0';
        tasks[i].start_time = 0;
        tasks[i].end_time = 0;
        tasks[i].priority = 0;
    }

    // Add some tasks
    add_task("Task 1", "Do some work", 10, 12, 3);
    add_task("Task 2", "Attend a meeting", 14, 16, 4);
    add_task("Task 3", "Take a break", 17, 19, 2);

    // Print the tasks
    print_tasks();

    // Execute the tasks
    for (int i = 0; i < MAX_TASKS; i++) {
        execute_task(i);
    }

    return 0;
}

// Function to print the tasks
void print_tasks(void) {
    int i;
    for (i = 0; i < MAX_TASKS; i++) {
        printf("%d. %s (%s) %s %s %d\n", i + 1, tasks[i].name, tasks[i].description,
               ctime(&tasks[i].start_time), ctime(&tasks[i].end_time), tasks[i].priority);
    }
}

// Function to add a task
void add_task(char *name, char *description, time_t start_time, time_t end_time, int priority) {
    int i;
    for (i = 0; i < MAX_TASKS; i++) {
        if (tasks[i].name[0] == '\0') {
            strcpy(tasks[i].name, name);
            strcpy(tasks[i].description, description);
            tasks[i].start_time = start_time;
            tasks[i].end_time = end_time;
            tasks[i].priority = priority;
            break;
        }
    }
}

// Function to remove a task
void remove_task(int index) {
    for (int i = index; i < MAX_TASKS - 1; i++) {
        tasks[i] = tasks[i + 1];
    }
    tasks[MAX_TASKS - 1].name[0] = '\0';
    tasks[MAX_TASKS - 1].description[0] = '\0';
    tasks[MAX_TASKS - 1].start_time = 0;
    tasks[MAX_TASKS - 1].end_time = 0;
    tasks[MAX_TASKS - 1].priority = 0;
}

// Function to execute a task
void execute_task(int index) {
    // Do some work here
    printf("Executing task %d: %s (%s)\n", index + 1, tasks[index].name, tasks[index].description);
}