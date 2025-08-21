//GPT-4o-mini DATASET v1.0 Category: Task Scheduler ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <pthread.h>
#include <time.h>
#include <signal.h>

#define MAX_TASKS 10
#define TASK_NAME_LEN 50

typedef struct Task {
    char name[TASK_NAME_LEN];
    int interval; // in seconds
    int next_run; // time to run next (in seconds)
    void (*task_function)(void);
} Task;

Task task_list[MAX_TASKS];
int task_count = 0;
pthread_mutex_t lock;

void* scheduler(void* arg);
void task1(void);
void task2(void);
void add_task(const char* name, int interval, void (*func)(void));

void task1(void) {
    printf("Task1 is running at %ld\n", time(NULL));
}

void task2(void) {
    printf("Task2 is running at %ld\n", time(NULL));
}

void add_task(const char* name, int interval, void (*func)(void)) {
    if (task_count < MAX_TASKS) {
        pthread_mutex_lock(&lock);
        strncpy(task_list[task_count].name, name, TASK_NAME_LEN);
        task_list[task_count].interval = interval;
        task_list[task_count].next_run = (int)time(NULL) + interval;
        task_list[task_count].task_function = func;
        task_count++;
        pthread_mutex_unlock(&lock);
    } else {
        fprintf(stderr, "Task list is full! Cannot add task: %s\n", name);
    }
}

void* scheduler(void* arg) {
    while (1) {
        sleep(1);
        int current_time = (int)time(NULL);
        
        pthread_mutex_lock(&lock);
        for (int i = 0; i < task_count; i++) {
            if (current_time >= task_list[i].next_run) {
                printf("Executing task: %s\n", task_list[i].name);
                task_list[i].task_function();
                task_list[i].next_run = current_time + task_list[i].interval;
            }
        }
        pthread_mutex_unlock(&lock);
    }
    return NULL;
}

void signal_handler(int signal) {
    printf("Received signal %d, terminating...\n", signal);
    pthread_mutex_destroy(&lock);
    exit(0);
}

int main(void) {
    signal(SIGINT, signal_handler);
    pthread_t scheduler_thread;
    
    // Initialize the mutex
    if (pthread_mutex_init(&lock, NULL) != 0) {
        printf("Mutex init failed\n");
        return 1;
    }
    
    // Add tasks to the scheduler
    add_task("Task1", 2, task1);
    add_task("Task2", 5, task2);

    // Create the scheduler thread
    if (pthread_create(&scheduler_thread, NULL, scheduler, NULL) != 0) {
        printf("Failed to create scheduler thread\n");
        return 1;
    }

    // Main thread waits for the scheduler thread to finish (will not happen)
    pthread_join(scheduler_thread, NULL);
    
    // Cleanup mutex (This line will never be reached in this example)
    pthread_mutex_destroy(&lock);
    
    return 0;
}