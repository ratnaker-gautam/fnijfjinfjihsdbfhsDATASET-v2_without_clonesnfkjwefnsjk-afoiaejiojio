//GPT-4o-mini DATASET v1.0 Category: Task Scheduler ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <time.h>
#include <pthread.h>
#include <semaphore.h>

#define MAX_TASKS 10
#define TASK_NAME_LENGTH 50

typedef struct {
    char name[TASK_NAME_LENGTH];
    int interval; // in seconds
    int run_time; // in seconds
} Task;

typedef struct {
    Task tasks[MAX_TASKS];
    int task_count;
    sem_t sem;
} Scheduler;

Scheduler scheduler;

// Function to initialize the scheduler
void init_scheduler() {
    scheduler.task_count = 0;
    sem_init(&scheduler.sem, 0, 1);
}

// Function to add a task to the scheduler
void add_task(const char *name, int interval, int run_time) {
    sem_wait(&scheduler.sem);
    if (scheduler.task_count < MAX_TASKS) {
        strncpy(scheduler.tasks[scheduler.task_count].name, name, TASK_NAME_LENGTH);
        scheduler.tasks[scheduler.task_count].interval = interval;
        scheduler.tasks[scheduler.task_count].run_time = run_time;
        scheduler.task_count++;
    } else {
        printf("Task limit reached. Unable to add task: %s\n", name);
    }
    sem_post(&scheduler.sem);
}

// Function to execute a task
void *execute_task(void *task) {
    Task *t = (Task *) task;
    printf("Task %s started.\n", t->name);
    sleep(t->run_time);
    printf("Task %s completed.\n", t->name);
    return NULL;
}

// Function to run the scheduler
void run_scheduler() {
    while (1) {
        sem_wait(&scheduler.sem);
        
        for (int i = 0; i < scheduler.task_count; i++) {
            Task *t = &scheduler.tasks[i];
            printf("Scheduling task: %s every %d seconds.\n", t->name, t->interval);
            pthread_t thread;
            pthread_create(&thread, NULL, execute_task, t);
            sleep(t->interval);
        }

        sem_post(&scheduler.sem);
    }
}

int main() {
    init_scheduler();

    add_task("Task1", 5, 3);
    add_task("Task2", 10, 2);
    add_task("Task3", 7, 4);
    add_task("Task4", 12, 6);

    printf("Starting scheduler...\n");
    run_scheduler();

    // Cleanup
    sem_destroy(&scheduler.sem);
    return 0;
}