//GPT-4o-mini DATASET v1.0 Category: Task Scheduler ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>
#include <unistd.h>

#define MAX_TASKS 10

typedef struct {
    void (*task)(void);  // Pointer to a task function
    int interval;        // Time interval in seconds
    int is_running;      // Flag to indicate if the task is running
} Task;

Task tasks[MAX_TASKS];
pthread_t task_threads[MAX_TASKS];
int task_count = 0;
pthread_mutex_t mutex;

void sample_task_one() {
    printf("Task One executed at: %ld\n", time(NULL));
}

void sample_task_two() {
    printf("Task Two executed at: %ld\n", time(NULL));
}

void* task_runner(void* arg) {
    Task* task = (Task*)arg;
    while (task->is_running) {
        sleep(task->interval);
        if (task->is_running) {
            task->task();
        }
    }
    return NULL;
}

void add_task(void (*task)(void), int interval) {
    if (task_count >= MAX_TASKS) {
        printf("Maximum number of tasks reached.\n");
        return;
    }
    
    pthread_mutex_lock(&mutex);
    tasks[task_count].task = task;
    tasks[task_count].interval = interval;
    tasks[task_count].is_running = 1;
    pthread_create(&task_threads[task_count], NULL, task_runner, &tasks[task_count]);
    task_count++;
    pthread_mutex_unlock(&mutex);
}

void stop_task(int index) {
    if (index < 0 || index >= task_count) {
        printf("Invalid task index.\n");
        return;
    }

    pthread_mutex_lock(&mutex);
    tasks[index].is_running = 0;
    pthread_join(task_threads[index], NULL);
    pthread_mutex_unlock(&mutex);
}

void cleanup_tasks() {
    for (int i = 0; i < task_count; i++) {
        stop_task(i);
    }
    task_count = 0;
}

int main() {
    pthread_mutex_init(&mutex, NULL);
    
    add_task(sample_task_one, 2);  // Run every 2 seconds
    add_task(sample_task_two, 3);   // Run every 3 seconds

    printf("Task Scheduler is running. Press Enter to stop...\n");
    getchar();  // Wait for user input

    cleanup_tasks();
    pthread_mutex_destroy(&mutex);
    printf("All tasks stopped. Exiting program.\n");
    
    return 0;
}