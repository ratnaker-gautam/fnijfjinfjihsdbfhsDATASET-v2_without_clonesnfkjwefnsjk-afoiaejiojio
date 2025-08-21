//GPT-4o-mini DATASET v1.0 Category: Task Scheduler ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <string.h>

#define MAX_TASKS 10
#define TASK_NAME_SIZE 20

typedef struct {
    char name[TASK_NAME_SIZE];
    int interval; // in seconds
    int duration; // in seconds
} Task;

typedef struct {
    Task tasks[MAX_TASKS];
    int count;
    pthread_mutex_t lock;
} TaskScheduler;

TaskScheduler scheduler;

void* execute_task(void* arg) {
    Task* task = (Task*)arg;
    printf("Starting task: %s\n", task->name);
    sleep(task->duration);
    printf("Ending task: %s\n", task->name);
    return NULL;
}

void schedule_task(const char* name, int interval, int duration) {
    pthread_mutex_lock(&scheduler.lock);
    if (scheduler.count < MAX_TASKS) {
        strcpy(scheduler.tasks[scheduler.count].name, name);
        scheduler.tasks[scheduler.count].interval = interval;
        scheduler.tasks[scheduler.count].duration = duration;
        scheduler.count++;
        printf("Scheduled task: %s, Interval: %d seconds, Duration: %d seconds\n", name, interval, duration);
    } else {
        printf("Cannot schedule more tasks. Max limit reached.\n");
    }
    pthread_mutex_unlock(&scheduler.lock);
}

void* task_scheduler(void* arg) {
    while (1) {
        for (int i = 0; i < scheduler.count; i++) {
            Task* task = &scheduler.tasks[i];
            printf("Task %s will execute in %d seconds...\n", task->name, task->interval);
            sleep(task->interval); // Wait for the next interval
            pthread_t task_thread;
            pthread_create(&task_thread, NULL, execute_task, task);
            pthread_detach(task_thread); // Detach the thread to avoid memory leaks
        }
    }
    return NULL;
}

int main() {
    scheduler.count = 0;
    pthread_mutex_init(&scheduler.lock, NULL);

    // Schedule tasks
    schedule_task("Task1", 6, 2);
    schedule_task("Task2", 4, 3);
    schedule_task("Task3", 5, 2);
    schedule_task("Task4", 7, 1);

    // Start the task scheduler in a separate thread
    pthread_t scheduler_thread;
    pthread_create(&scheduler_thread, NULL, task_scheduler, NULL);
    
    // Run for 30 seconds, then exit
    sleep(30);
    printf("Stopping task scheduler...\n");

    // Cleanup
    pthread_cancel(scheduler_thread);
    pthread_join(scheduler_thread, NULL);
    pthread_mutex_destroy(&scheduler.lock);
    printf("Task scheduler stopped.\n");
    
    return 0;
}