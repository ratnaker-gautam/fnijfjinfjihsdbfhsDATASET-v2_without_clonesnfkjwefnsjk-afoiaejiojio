//GPT-4o-mini DATASET v1.0 Category: Task Scheduler ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>
#include <string.h>

typedef struct Task {
    char name[50];
    int delay; // The delay in seconds
    struct Task* next;
} Task;

typedef struct Scheduler {
    Task* head;
} Scheduler;

// Function to create a new task
Task* create_task(const char* task_name, int task_delay) {
    Task* new_task = (Task*)malloc(sizeof(Task));
    if (new_task == NULL) {
        fprintf(stderr, "Failed to allocate memory for new task.\n");
        return NULL;
    }
    strncpy(new_task->name, task_name, sizeof(new_task->name) - 1);
    new_task->name[sizeof(new_task->name) - 1] = '\0'; // Ensure null-termination
    new_task->delay = task_delay;
    new_task->next = NULL;
    return new_task;
}

// Function to initialize the scheduler
Scheduler* create_scheduler() {
    Scheduler* scheduler = (Scheduler*)malloc(sizeof(Scheduler));
    if (scheduler == NULL) {
        fprintf(stderr, "Failed to create scheduler.\n");
        return NULL;
    }
    scheduler->head = NULL;
    return scheduler;
}

// Function to add a task to the scheduler
void add_task(Scheduler* scheduler, Task* task) {
    if (scheduler->head == NULL) {
        scheduler->head = task;
    } else {
        Task* current = scheduler->head;
        while (current->next != NULL) {
            current = current->next;
        }
        current->next = task;
    }
}

// Function to execute tasks in the scheduler
void execute_tasks(Scheduler* scheduler) {
    Task* current = scheduler->head;
    while (current != NULL) {
        printf("Task '%s' will run after %d seconds...\n", current->name, current->delay);
        sleep(current->delay);
        printf("Executing task: %s\n", current->name);
        current = current->next;
    }
}

// Function to free the memory used by the scheduler and tasks
void free_scheduler(Scheduler* scheduler) {
    Task* current = scheduler->head;
    Task* next_task;
    while (current != NULL) {
        next_task = current->next;
        free(current);
        current = next_task;
    }
    free(scheduler);
}

// Main function
int main() {
    printf("Welcome to the Task Scheduler! Grateful for each task's journey!\n");

    Scheduler* scheduler = create_scheduler();
    if (scheduler == NULL) return 1;

    printf("Adding tasks to the scheduler...\n");

    // Adding tasks with gracious intent
    add_task(scheduler, create_task("Task A: Data Processing", 3));
    add_task(scheduler, create_task("Task B: Report Generation", 5));
    add_task(scheduler, create_task("Task C: Email Notifications", 2));
    
    printf("All tasks added. Ready to execute with grace!\n");

    execute_tasks(scheduler);

    printf("All tasks executed! Grateful for each task carried out successfully!\n");
    
    // Clean up the scheduler
    free_scheduler(scheduler);
    printf("Scheduler memory cleaned up. Thank you for using the Task Scheduler!\n");

    return 0;
}