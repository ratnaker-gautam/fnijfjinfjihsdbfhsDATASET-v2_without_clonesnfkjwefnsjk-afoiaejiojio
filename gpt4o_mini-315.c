//GPT-4o-mini DATASET v1.0 Category: Task Scheduler ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <time.h>
#include <string.h>

#define MAX_TASKS 10
#define TASK_NAME_LENGTH 50
#define MAX_TASK_TIME 60

typedef struct {
    char name[TASK_NAME_LENGTH];
    int interval; // in seconds
    int duration; // in seconds
} Task;

// Global variables
Task task_list[MAX_TASKS];
int task_count = 0;
pthread_mutex_t lock;

// Function to add a task
void add_task(const char *name, int interval, int duration) {
    if (task_count < MAX_TASKS) {
        pthread_mutex_lock(&lock);
        strncpy(task_list[task_count].name, name, TASK_NAME_LENGTH);
        task_list[task_count].interval = interval;
        task_list[task_count].duration = duration;
        task_count++;
        pthread_mutex_unlock(&lock);
        printf("Added task: %s\n", name);
    } else {
        printf("Task limit reached!\n");
    }
}

// Task function that simulates a running task
void *run_task(void *arg) {
    Task *task = (Task *)arg;
    printf("Starting task: %s\n", task->name);
    sleep(task->duration);
    printf("Task %s completed!\n", task->name);
    return NULL;
}

// Function to execute tasks based on their intervals
void *task_scheduler(void *arg) {
    while (1) {
        pthread_mutex_lock(&lock);
        for (int i = 0; i < task_count; i++) {
            printf("Executing task: %s\n", task_list[i].name);
            pthread_t tid;
            pthread_create(&tid, NULL, run_task, (void *)&task_list[i]);
            pthread_detach(tid); // Automatically clean up when finished
            sleep(task_list[i].interval); // Wait for interval time
        }
        pthread_mutex_unlock(&lock);
    }
    return NULL;
}

// Function to display all tasks
void display_tasks() {
    pthread_mutex_lock(&lock);
    printf("Current Task List:\n");
    for (int i = 0; i < task_count; i++) {
        printf("Task: %s, Interval: %d seconds, Duration: %d seconds\n",
               task_list[i].name,
               task_list[i].interval,
               task_list[i].duration);
    }
    pthread_mutex_unlock(&lock);
}

// Main function
int main() {
    pthread_mutex_init(&lock, NULL);

    // Adding some tasks
    add_task("Task1", 5, 10);
    add_task("Task2", 3, 8);
    add_task("Task3", 7, 12);
    
    display_tasks();

    // Start the scheduler thread
    pthread_t scheduler_tid;
    pthread_create(&scheduler_tid, NULL, task_scheduler, NULL);

    // Keep the main thread running for a while to observe the tasks
    sleep(30);

    // Cleanup
    pthread_cancel(scheduler_tid);
    pthread_mutex_destroy(&lock);
    return 0;
}