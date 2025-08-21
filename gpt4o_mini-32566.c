//GPT-4o-mini DATASET v1.0 Category: Threading Library Implementation ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <string.h>
#include <unistd.h>

#define MAX_TASKS 10

typedef struct {
    char title[50];
    int duration; // duration in seconds
} Task;

typedef struct {
    Task tasks[MAX_TASKS];
    int count;
} TaskManager;

pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

void* execute_task(void* arg) {
    Task* task = (Task*)arg;

    // Simulate task processing
    printf("Starting task: %s for %d seconds...\n", task->title, task->duration);
    sleep(task->duration);
    printf("Completed task: %s\n", task->title);
    
    return NULL;
}

void initialize_task(Task* task, const char* title, int duration) {
    strncpy(task->title, title, sizeof(task->title) - 1);
    task->duration = duration;
}

void add_task(TaskManager* manager, const char* title, int duration) {
    pthread_mutex_lock(&mutex);
    if (manager->count < MAX_TASKS) {
        initialize_task(&manager->tasks[manager->count], title, duration);
        manager->count++;
    } else {
        printf("Task manager is full! Can't add more tasks.\n");
    }
    pthread_mutex_unlock(&mutex);
}

void process_tasks(TaskManager* manager) {
    pthread_t threads[MAX_TASKS];
    int i;

    for (i = 0; i < manager->count; i++) {
        if (pthread_create(&threads[i], NULL, execute_task, (void*)&manager->tasks[i]) != 0) {
            perror("Failed to create thread");
            exit(EXIT_FAILURE);
        }
    }

    // Wait for all threads to finish
    for (i = 0; i < manager->count; i++) {
        pthread_join(threads[i], NULL);
    }
}

int main() {
    TaskManager manager;
    manager.count = 0;

    // Adding tasks to the manager
    add_task(&manager, "Write report", 3);
    add_task(&manager, "Read emails", 2);
    add_task(&manager, "Team meeting", 1);
    add_task(&manager, "Code review", 4);
    add_task(&manager, "Implement feature", 5);

    printf("Processing tasks...\n");
    process_tasks(&manager);

    printf("All tasks completed.\n");
    return 0;
}