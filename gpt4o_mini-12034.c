//GPT-4o-mini DATASET v1.0 Category: Task Scheduler ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <pthread.h>
#include <signal.h>
#include <time.h>

#define MAX_TASKS 10
#define TASK_NAME_LENGTH 50
#define MAX_DESCRIPTION 100
#define START_DELAY 1  // Start task scheduling after 1 second

typedef struct {
    char name[TASK_NAME_LENGTH];
    char description[MAX_DESCRIPTION];
    time_t exec_time;
    int interval;  // in seconds
    pthread_t thread_id;
    int is_running;
} Task;

Task tasks[MAX_TASKS];
int task_count = 0;
pthread_mutex_t task_mutex = PTHREAD_MUTEX_INITIALIZER;

void* execute_task(void* arg) {
    Task* task = (Task*)arg;
    
    while (task->is_running) {
        time_t now = time(NULL);
        if (now >= task->exec_time) {
            printf("Executing Task: %s - %s\n", task->name, task->description);
            task->exec_time += task->interval;  // Reschedule the task
        }
        sleep(1);  // Prevent CPU overload
    }
    return NULL;
}

void add_task(const char* name, const char* description, int interval) {
    pthread_mutex_lock(&task_mutex);
    
    if (task_count < MAX_TASKS) {
        Task* new_task = &tasks[task_count++];
        strncpy(new_task->name, name, TASK_NAME_LENGTH);
        strncpy(new_task->description, description, MAX_DESCRIPTION);
        new_task->exec_time = time(NULL) + START_DELAY;
        new_task->interval = interval;
        new_task->is_running = 1;

        pthread_create(&new_task->thread_id, NULL, execute_task, new_task);
        printf("Added Task: %s with interval %d seconds.\n", new_task->name, new_task->interval);
    } else {
        printf("Task limit reached! Cannot add more tasks.\n");
    }
    
    pthread_mutex_unlock(&task_mutex);
}

void remove_task(const char* name) {
    pthread_mutex_lock(&task_mutex);
    
    for (int i = 0; i < task_count; i++) {
        if (strcmp(tasks[i].name, name) == 0) {
            tasks[i].is_running = 0;
            pthread_join(tasks[i].thread_id, NULL);
            printf("Removed Task: %s\n", tasks[i].name);
            tasks[i] = tasks[--task_count];  // Remove from the array
            break;
        }
    }
    
    pthread_mutex_unlock(&task_mutex);
}

void print_tasks() {
    pthread_mutex_lock(&task_mutex);
    
    printf("Current Tasks:\n");
    for (int i = 0; i < task_count; i++) {
        printf(" - %s (interval: %d seconds)\n", tasks[i].name, tasks[i].interval);
    }
    
    pthread_mutex_unlock(&task_mutex);
}

void signal_handler(int signal) {
    if (signal == SIGINT) {
        printf("\nShutting down Task Scheduler... Cleaning up tasks...\n");
        for (int i = 0; i < task_count; i++) {
            tasks[i].is_running = 0;
            pthread_join(tasks[i].thread_id, NULL);
        }
        exit(0);
    }
}

int main() {
    signal(SIGINT, signal_handler);

    add_task("Task1", "Print current time", 2);
    add_task("Task2", "Print a greeting", 3);
    add_task("Task3", "Check system load", 5);
    
    while (1) {
        print_tasks();
        sleep(5);  // Refresh task list every 5 seconds
    }

    return 0;
}