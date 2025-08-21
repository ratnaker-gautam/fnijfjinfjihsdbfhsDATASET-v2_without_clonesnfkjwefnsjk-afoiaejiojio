//GPT-4o-mini DATASET v1.0 Category: Task Scheduler ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <time.h>
#include <string.h>

#define MAX_TASKS 10

typedef struct {
    void (*task)(void); // Function pointer for the task
    int delay; // Delay in seconds
} ScheduledTask;

ScheduledTask task_list[MAX_TASKS];
int task_count = 0;

// Function to add a new task
void add_task(void (*task)(void), int delay) {
    if (task_count < MAX_TASKS) {
        task_list[task_count].task = task;
        task_list[task_count].delay = delay;
        task_count++;
        printf("Task %d added with a delay of %d seconds!\n", task_count, delay);
    } else {
        printf("Sorry, the task list is full! Can't add more tasks.\n");
    }
}

// Example tasks
void hello_task() {
    printf("Hello, World! This task is running!\n");
}

void time_print_task() {
    time_t now = time(NULL);
    printf("Current time: %s", ctime(&now));
}

// Function to execute tasks based on their delay
void* execute_tasks(void* arg) {
    while (1) {
        for (int i = 0; i < task_count; i++) {
            sleep(task_list[i].delay);
            task_list[i].task(); // Execute the task
            task_list[i].delay = 0; // Reset delay to prevent re-execution
        }
        break; // Exit after executing all tasks
    }
    return NULL;
}

// Main program
int main() {
    printf("Welcome to the C Task Scheduler! 🚀\n");
    
    // Adding tasks
    add_task(hello_task, 2);       // Hello task will run after 2 seconds
    add_task(time_print_task, 5);   // Time print task will run after 5 seconds

    // Creating a thread for executing tasks
    pthread_t task_thread;
    if (pthread_create(&task_thread, NULL, execute_tasks, NULL)) {
        fprintf(stderr, "Error creating thread\n");
        return 1;
    }

    printf("Tasks have been scheduled! ⚡\n");
    
    // Wait for the task execution thread to finish
    pthread_join(task_thread, NULL);
    
    printf("All tasks have been executed! ✅ Goodbye!\n");
    return 0;
}