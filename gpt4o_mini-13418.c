//GPT-4o-mini DATASET v1.0 Category: Task Scheduler ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>
#include <string.h>
#include <pthread.h>
#include <signal.h>

#define MAX_TASKS 100
#define MAX_NAME_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    int interval; // Interval in seconds
    time_t next_run;
    void (*task_function)(void);
} Task;

Task task_list[MAX_TASKS];
int task_count = 0;
pthread_mutex_t task_mutex;
volatile sig_atomic_t keep_running = 1;

void signal_handler(int sig) {
    keep_running = 0;
}

void sample_task() {
    printf("Executing sample task...\n");
    // Simulate some work
    sleep(1);
    printf("Sample task completed.\n");
}

void add_task(const char* name, int interval, void (*task_function)(void)) {
    pthread_mutex_lock(&task_mutex);
    if (task_count < MAX_TASKS) {
        strncpy(task_list[task_count].name, name, MAX_NAME_LENGTH - 1);
        task_list[task_count].name[MAX_NAME_LENGTH - 1] = '\0'; // Safety null-termination
        task_list[task_count].interval = interval;
        task_list[task_count].next_run = time(NULL) + interval;
        task_list[task_count].task_function = task_function;
        task_count++;
    } else {
        printf("Task limit reached. Cannot add more tasks.\n");
    }
    pthread_mutex_unlock(&task_mutex);
}

void run_scheduler() {
    while (keep_running) {
        time_t current_time = time(NULL);

        pthread_mutex_lock(&task_mutex);
        for (int i = 0; i < task_count; i++) {
            if (current_time >= task_list[i].next_run) {
                task_list[i].task_function();
                task_list[i].next_run = current_time + task_list[i].interval;
            }
        }
        pthread_mutex_unlock(&task_mutex);
        
        // Sleep for a short while to prevent busy waiting
        usleep(10000); // Sleep for 10 ms
    }
}

void list_tasks() {
    pthread_mutex_lock(&task_mutex);
    printf("\nCurrent Tasks:\n");
    for (int i = 0; i < task_count; i++) {
        printf("Task %d: %s - every %d seconds\n", i + 1, task_list[i].name, task_list[i].interval);
    }
    pthread_mutex_unlock(&task_mutex);
}

int main() {
    signal(SIGINT, signal_handler);
    
    // Initialize mutex
    if (pthread_mutex_init(&task_mutex, NULL) != 0) {
        fprintf(stderr, "Failed to initialize mutex\n");
        return EXIT_FAILURE;
    }

    // Add some sample tasks
    add_task("Task1", 5, sample_task);
    add_task("Task2", 10, sample_task);
    
    // List initial tasks
    list_tasks();
    
    // Start the scheduler
    printf("Starting task scheduler...\n");
    run_scheduler();
    
    // Cleanup
    pthread_mutex_destroy(&task_mutex);
    printf("\nTask scheduler stopped.\n");
    
    return EXIT_SUCCESS;
}