//GPT-4o-mini DATASET v1.0 Category: Task Scheduler ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <string.h>
#include <time.h>
#include <pthread.h>

#define MAX_TASKS 10
#define TASK_NAME_LEN 50
#define TASK_INTERVAL 5 // seconds

typedef struct {
    char name[TASK_NAME_LEN];
    int interval; // in seconds
    int id; // Unique task ID
    time_t last_run;
} Task;

typedef struct {
    Task tasks[MAX_TASKS];
    int count;
    pthread_mutex_t mutex;
} TaskScheduler;

TaskScheduler scheduler;

void* task_manager(void* arg) {
    while (1) {
        time_t current_time = time(NULL);
        pthread_mutex_lock(&scheduler.mutex);
        for (int i = 0; i < scheduler.count; i++) {
            if (difftime(current_time, scheduler.tasks[i].last_run) >= scheduler.tasks[i].interval) {
                printf("Executing task: %s (ID: %d)\n", scheduler.tasks[i].name, scheduler.tasks[i].id);
                scheduler.tasks[i].last_run = current_time; // Update last run time
            }
        }
        pthread_mutex_unlock(&scheduler.mutex);
        sleep(1); // Sleep for a while before checking again
    }
    return NULL;
}

void add_task(const char* name, int interval) {
    pthread_mutex_lock(&scheduler.mutex);
    if (scheduler.count < MAX_TASKS) {
        Task new_task;
        strncpy(new_task.name, name, TASK_NAME_LEN);
        new_task.interval = interval;
        new_task.id = scheduler.count + 1; // Unique ID
        new_task.last_run = time(NULL); // Initialize last run time
        scheduler.tasks[scheduler.count++] = new_task;
        printf("Added task: %s (ID: %d)\n", new_task.name, new_task.id);
    } else {
        printf("Task limit reached. Cannot add more tasks.\n");
    }
    pthread_mutex_unlock(&scheduler.mutex);
}

void list_tasks() {
    pthread_mutex_lock(&scheduler.mutex);
    printf("Current tasks in the scheduler:\n");
    for (int i = 0; i < scheduler.count; i++) {
        printf("  Task ID: %d, Name: %s, Interval: %d seconds\n",
               scheduler.tasks[i].id, scheduler.tasks[i].name, scheduler.tasks[i].interval);
    }
    pthread_mutex_unlock(&scheduler.mutex);
}

void signal_handler(int signum) {
    printf("Received signal %d, exiting scheduler...\n", signum);
    exit(0);
}

int main() {
    // Initialize the task scheduler
    scheduler.count = 0;
    pthread_mutex_init(&scheduler.mutex, NULL);
    signal(SIGINT, signal_handler); // Capture Ctrl+C to exit gracefully

    // Create a thread for managing tasks
    pthread_t thread_id;
    pthread_create(&thread_id, NULL, task_manager, NULL);

    // Adding example tasks
    add_task("Task A", 3);
    add_task("Task B", 5);
    add_task("Task C", 2);

    // List current tasks
    list_tasks();

    // Wait for the task manager to finish
    pthread_join(thread_id, NULL);
    pthread_mutex_destroy(&scheduler.mutex);

    return 0;
}