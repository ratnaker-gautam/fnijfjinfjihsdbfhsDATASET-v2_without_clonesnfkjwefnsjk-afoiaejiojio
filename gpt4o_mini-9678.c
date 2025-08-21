//GPT-4o-mini DATASET v1.0 Category: Task Scheduler ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <pthread.h>
#include <semaphore.h>
#include <time.h>

#define MAX_TASKS 10
#define TASK_NAME_LENGTH 50
#define TIME_BUFFER 26

typedef struct {
    char name[TASK_NAME_LENGTH];
    int interval; // interval in seconds
    int duration; // duration in seconds
    time_t next_run;
} Task;

typedef struct {
    Task tasks[MAX_TASKS];
    int task_count;
    sem_t task_sem;
} TaskScheduler;

// Function to initialize the task scheduler
void init_scheduler(TaskScheduler* scheduler) {
    scheduler->task_count = 0;
    sem_init(&scheduler->task_sem, 0, 1);
}

// Function to add a task to the scheduler
int add_task(TaskScheduler* scheduler, const char* name, int interval, int duration) {
    sem_wait(&scheduler->task_sem);
    if (scheduler->task_count >= MAX_TASKS) {
        sem_post(&scheduler->task_sem);
        return -1; // Scheduler full
    }
    Task* new_task = &scheduler->tasks[scheduler->task_count++];
    strncpy(new_task->name, name, TASK_NAME_LENGTH);
    new_task->interval = interval;
    new_task->duration = duration;
    new_task->next_run = time(NULL) + interval; // Schedule first run
    sem_post(&scheduler->task_sem);
    return 0; // Success
}

// Function to execute a task
void execute_task(Task* task) {
    printf("Executing task: %s\n", task->name);
    sleep(task->duration); // Simulate task duration
    printf("Completed task: %s\n", task->name);
}

// Function to run the scheduler
void* run_scheduler(void* arg) {
    TaskScheduler* scheduler = (TaskScheduler*)arg;
    while (1) {
        sem_wait(&scheduler->task_sem);
        time_t now = time(NULL);
        for (int i = 0; i < scheduler->task_count; ++i) {
            if (scheduler->tasks[i].next_run <= now) {
                execute_task(&scheduler->tasks[i]);
                // Reschedule the task
                scheduler->tasks[i].next_run = now + scheduler->tasks[i].interval;
            }
        }
        sem_post(&scheduler->task_sem);
        sleep(1); // Check every second
    }
    return NULL;
}

// Function to display the scheduler tasks
void display_tasks(TaskScheduler* scheduler) {
    sem_wait(&scheduler->task_sem);
    printf("\nScheduled Tasks:\n");
    for (int i = 0; i < scheduler->task_count; ++i) {
        printf("Task #%d: Name: %s, Interval: %d seconds, Duration: %d seconds\n",
               i + 1, scheduler->tasks[i].name, scheduler->tasks[i].interval, scheduler->tasks[i].duration);
    }
    sem_post(&scheduler->task_sem);
}

// Main function
int main() {
    TaskScheduler scheduler;
    init_scheduler(&scheduler);
    
    // Sample task addition
    add_task(&scheduler, "Data Backup", 5, 2);
    add_task(&scheduler, "System Cleanup", 10, 1);
    
    pthread_t scheduler_thread;
    pthread_create(&scheduler_thread, NULL, run_scheduler, &scheduler);
    
    // Displaying the tasks
    display_tasks(&scheduler);
    
    // Allow the scheduler to run for a while
    sleep(30); // Run for 30 seconds
    pthread_cancel(scheduler_thread);
    
    // Cleanup
    sem_destroy(&scheduler.task_sem);
    return 0;
}