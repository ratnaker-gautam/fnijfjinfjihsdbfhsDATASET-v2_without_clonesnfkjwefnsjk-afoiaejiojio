//GPT-4o-mini DATASET v1.0 Category: Threading Library Implementation ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

#define MAX_TASKS 10

typedef struct {
    int id;
    int data;
    int result;
} Task;

typedef struct {
    Task tasks[MAX_TASKS];
    int count;
    pthread_mutex_t lock;
} TaskManager;

void* execute_task(void* arg) {
    Task* task = (Task*)arg;
    
    printf("Task %d starting with data %d\n", task->id, task->data);
    // Simulate some work with sleep
    sleep(rand() % 3 + 1);
    
    // Simulate processing: sum of digits
    task->result = 0;
    for (int i = 0; i < task->data; i++) {
        task->result += i;
    }
    
    printf("Task %d completed with result %d\n", task->id, task->result);
    return NULL;
}

void init_task_manager(TaskManager* manager) {
    manager->count = 0;
    pthread_mutex_init(&manager->lock, NULL);
}

void add_task(TaskManager* manager, int data) {
    pthread_mutex_lock(&manager->lock);
    
    if (manager->count < MAX_TASKS) {
        Task* new_task = &manager->tasks[manager->count];
        new_task->id = manager->count;
        new_task->data = data;
        new_task->result = 0;

        manager->count++;
    } else {
        printf("Task limit reached!\n");
    }
    
    pthread_mutex_unlock(&manager->lock);
}

void run_tasks(TaskManager* manager) {
    pthread_t threads[MAX_TASKS];

    for (int i = 0; i < manager->count; i++) {
        pthread_create(&threads[i], NULL, execute_task, (void*)&manager->tasks[i]);
    }

    for (int i = 0; i < manager->count; i++) {
        pthread_join(threads[i], NULL);
    }
}

void cleanup_task_manager(TaskManager* manager) {
    pthread_mutex_destroy(&manager->lock);
}

int main() {
    TaskManager manager;
    init_task_manager(&manager);
    
    // Add some tasks to the manager
    for (int i = 1; i <= 5; i++) {
        add_task(&manager, i * 100);
    }

    run_tasks(&manager);
    
    // Display all results
    printf("\nTask Results:\n");
    for (int i = 0; i < manager.count; i++) {
        printf("Task %d: Result = %d\n", manager.tasks[i].id, manager.tasks[i].result);
    }

    cleanup_task_manager(&manager);
    return 0;
}