//GPT-4o-mini DATASET v1.0 Category: Task Scheduler ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#include <pthread.h>

#define MAX_TASKS 10
#define TASK_NAME_SIZE 50

typedef struct {
    char name[TASK_NAME_SIZE];
    int interval; // in seconds
    int duration; // in seconds
} Task;

typedef struct {
    Task tasks[MAX_TASKS];
    int count;
    pthread_mutex_t lock;
} Scheduler;

Scheduler scheduler;

void* task_runner(void* arg) {
    Task* task = (Task*)arg;
    printf("Scheduled Task: %s started.\n", task->name);
    sleep(task->duration);
    printf("Scheduled Task: %s completed.\n", task->name);
    return NULL;
}

void schedule_task(const char* name, int interval, int duration) {
    pthread_mutex_lock(&scheduler.lock);
    
    if (scheduler.count < MAX_TASKS) {
        strcpy(scheduler.tasks[scheduler.count].name, name);
        scheduler.tasks[scheduler.count].interval = interval;
        scheduler.tasks[scheduler.count].duration = duration;
        scheduler.count++;
        
        printf("Task added: %s (Interval: %d seconds, Duration: %d seconds)\n", 
               name, interval, duration);
    } else {
        printf("Scheduler is full. Cannot schedule more tasks.\n");
    }

    pthread_mutex_unlock(&scheduler.lock);
}

void* scheduler_runner(void* arg) {
    while(1) {
        sleep(1);
        
        // Get current time
        time_t now;
        time(&now);
        struct tm* local = localtime(&now);
        printf("\nCurrent Time: %02d:%02d:%02d\n", 
               local->tm_hour, local->tm_min, local->tm_sec);
        
        pthread_mutex_lock(&scheduler.lock);
        for (int i = 0; i < scheduler.count; i++) {
            printf("Checking Task: %s\n", scheduler.tasks[i].name);
            if (local->tm_sec % scheduler.tasks[i].interval == 0) {
                // Here, we can create a new thread to run the task
                pthread_t task_thread;
                pthread_create(&task_thread, NULL, task_runner, 
                               (void*)&scheduler.tasks[i]);
                pthread_detach(task_thread);
                // Prevent multiple invocations in the same second
                sleep(1);
            }
        }
        pthread_mutex_unlock(&scheduler.lock);
    }
    return NULL;
}

int main() {
    // Initialize the scheduler
    scheduler.count = 0;
    pthread_mutex_init(&scheduler.lock, NULL);

    // Schedule some tasks
    schedule_task("Task1", 5, 3); // Runs every 5 seconds, lasts 3 seconds
    schedule_task("Task2", 10, 2); // Runs every 10 seconds, lasts 2 seconds
    schedule_task("Task3", 15, 4); // Runs every 15 seconds, lasts 4 seconds

    // Start the scheduler
    pthread_t scheduler_thread;
    pthread_create(&scheduler_thread, NULL, scheduler_runner, NULL);

    // Keep the main program alive to allow the scheduler to run
    while(1) {
        sleep(1);
    }

    pthread_mutex_destroy(&scheduler.lock);
    return 0;
}