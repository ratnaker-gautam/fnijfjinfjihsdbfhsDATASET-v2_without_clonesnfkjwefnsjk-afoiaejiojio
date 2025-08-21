//GPT-4o-mini DATASET v1.0 Category: Task Scheduler ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <pthread.h>
#include <time.h>

#define MAX_TASKS 10
#define TASK_NAME_LEN 50
#define STACK_SIZE 1024 * 64

typedef struct {
    char name[TASK_NAME_LEN];
    int interval; // in seconds
    void (*task_function)(void);
} Task;

Task tasks[MAX_TASKS];
int task_count = 0;
pthread_mutex_t lock;

void add_task(const char *name, int interval, void (*task_function)(void)) {
    if (task_count < MAX_TASKS) {
        strncpy(tasks[task_count].name, name, TASK_NAME_LEN);
        tasks[task_count].interval = interval;
        tasks[task_count].task_function = task_function;
        task_count++;
        printf("Task added: %s with interval %d seconds\n", name, interval);
    } else {
        printf("Cannot add more tasks, reached maximum limit.\n");
    }
}

void *run_tasks(void *arg) {
    while (1) {
        for (int i = 0; i < task_count; i++) {
            pthread_mutex_lock(&lock);
            tasks[i].task_function();
            pthread_mutex_unlock(&lock);
            sleep(tasks[i].interval);
        }
    }
    return NULL;
}

void sample_task1() {
    printf("Executing Task 1: Sample Task 1 executed at %ld\n", time(NULL));
}

void sample_task2() {
    printf("Executing Task 2: Sample Task 2 executed at %ld\n", time(NULL));
}

void sample_task3() {
    printf("Executing Task 3: Sample Task 3 executed at %ld\n", time(NULL));
}

int main() {
    pthread_t task_thread;

    // Initialize mutex lock
    pthread_mutex_init(&lock, NULL);

    // Adding sample tasks with their respective intervals
    add_task("Sample Task 1", 3, sample_task1);
    add_task("Sample Task 2", 5, sample_task2);
    add_task("Sample Task 3", 7, sample_task3);
    
    // Create a thread that will run all tasks
    if (pthread_create(&task_thread, NULL, run_tasks, NULL) != 0) {
        fprintf(stderr, "Error creating thread.\n");
        return 1;
    }

    // Ensure that the main thread doesn't terminate immediately
    pthread_join(task_thread, NULL);

    // Clean up
    pthread_mutex_destroy(&lock);
    return 0;
}