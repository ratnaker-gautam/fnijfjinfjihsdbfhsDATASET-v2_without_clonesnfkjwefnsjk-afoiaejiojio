//GPT-4o-mini DATASET v1.0 Category: Task Scheduler ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <semaphore.h>
#include <time.h>
#include <string.h>

#define MAX_TASKS 10
#define MAX_NAME_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    int interval; // Interval in seconds
    int duration; // Duration in seconds
} Task;

typedef struct {
    Task tasks[MAX_TASKS];
    int count;
    sem_t sem;
} Scheduler;

void* execute_task(void* arg) {
    Task* task = (Task*)arg;
    printf("Executing task: %s\n", task->name);
    sleep(task->duration);
    printf("Finished task: %s\n", task->name);
    return NULL;
}

void* scheduler_run(void* arg) {
    Scheduler* scheduler = (Scheduler*)arg;
    while (1) {
        for (int i = 0; i < scheduler->count; i++) {
            Task* current_task = &scheduler->tasks[i];
            sem_wait(&scheduler->sem); // Wait for semaphore
            pthread_t thread_id;
            pthread_create(&thread_id, NULL, execute_task, current_task);
            pthread_detach(thread_id); // Detach thread to clean up after itself
            sem_post(&scheduler->sem); // Signal semaphore for next task
            sleep(current_task->interval);
        }
    }
    return NULL;
}

void add_task(Scheduler* scheduler, const char* name, int interval, int duration) {
    if (scheduler->count < MAX_TASKS) {
        strncpy(scheduler->tasks[scheduler->count].name, name, MAX_NAME_LENGTH);
        scheduler->tasks[scheduler->count].interval = interval;
        scheduler->tasks[scheduler->count].duration = duration;
        scheduler->count++;
    } else {
        printf("Task limit reached!\n");
    }
}

void initialize_scheduler(Scheduler* scheduler) {
    scheduler->count = 0;
    sem_init(&scheduler->sem, 0, 1);
}

void cleanup_scheduler(Scheduler* scheduler) {
    sem_destroy(&scheduler->sem);
}

int main() {
    Scheduler scheduler;
    initialize_scheduler(&scheduler);

    add_task(&scheduler, "Task 1", 3, 2);
    add_task(&scheduler, "Task 2", 5, 1);
    add_task(&scheduler, "Task 3", 4, 3);
    add_task(&scheduler, "Task 4", 8, 2);
    add_task(&scheduler, "Task 5", 7, 2);

    pthread_t scheduler_thread;
    pthread_create(&scheduler_thread, NULL, scheduler_run, &scheduler);
    
    printf("Scheduler started...\n");
    
    // Let it run for a limited time then clean up
    sleep(30); // Run scheduler for 30 seconds before exiting
    cleanup_scheduler(&scheduler);
    
    return 0;
}