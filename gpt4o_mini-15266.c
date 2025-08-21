//GPT-4o-mini DATASET v1.0 Category: System boot optimizer ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <time.h>

#define NUM_TASKS 5

// Function pointers for different boot tasks
void *initialize_devices(void *arg);
void *check_file_system(void *arg);
void *load_kernel_modules(void *arg);
void *start_services(void *arg);
void *check_system_health(void *arg);

const char *task_names[] = {
    "Initializing Devices",
    "Checking File System Integrity",
    "Loading Kernel Modules",
    "Starting Services",
    "Checking System Health"
};

typedef struct {
    int task_id;
    int wait_time;  // Simulated task duration in seconds
} BootTask;

void *boot_task(void *arg) {
    BootTask *task = (BootTask *)arg;
    printf("Task [%d]: %s started.\n", task->task_id, task_names[task->task_id]);
    sleep(task->wait_time); // Simulate time-consuming task
    printf("Task [%d]: %s completed.\n", task->task_id, task_names[task->task_id]);
    free(task); // Free allocated memory
    return NULL;
}

int main() {
    pthread_t threads[NUM_TASKS];
    int task_durations[NUM_TASKS] = {2, 3, 1, 4, 2}; // Durations for each task

    printf("System Boot Optimizer Starting...\n");
    
    for (int i = 0; i < NUM_TASKS; i++) {
        BootTask *task = malloc(sizeof(BootTask));
        if (task == NULL) {
            fprintf(stderr, "Failed to allocate memory for task.\n");
            return 1;
        }
        task->task_id = i;
        task->wait_time = task_durations[i];

        if (pthread_create(&threads[i], NULL, boot_task, (void *)task) != 0) {
            fprintf(stderr, "Error creating thread for task %d.\n", i);
            free(task); // Cleanup on error
            return 1;
        }
    }

    // Join threads to ensure all tasks are completed before exiting
    for (int i = 0; i < NUM_TASKS; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("All boot tasks completed successfully.\n");
    printf("System Boot Optimizer has finished!\n");

    return 0;
}