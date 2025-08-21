//GPT-4o-mini DATASET v1.0 Category: Task Scheduler ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>
#include <string.h>
#include <pthread.h>

#define MAX_TASKS 10
#define TASK_NAME_LENGTH 50

typedef struct {
    char name[TASK_NAME_LENGTH];
    int interval; // in seconds
    void (*task_func)(void);
} Task;

typedef struct {
    Task tasks[MAX_TASKS];
    int task_count;
    pthread_t thread_id;
    int running;
} TaskScheduler;

void task1() {
    printf("🎉 Task 1 is running! Current time: %s", ctime(&(time_t){time(NULL)}));
}

void task2() {
    printf("🔥 Task 2 is running! Current time: %s", ctime(&(time_t){time(NULL)}));
}

void task3() {
    printf("✨ Task 3 is running! Current time: %s", ctime(&(time_t){time(NULL)}));
}

void *run_tasks(void *arg) {
    TaskScheduler *scheduler = (TaskScheduler *)arg;
    while (scheduler->running) {
        for (int i = 0; i < scheduler->task_count; i++) {
            sleep(scheduler->tasks[i].interval);
            scheduler->tasks[i].task_func();
        }
    }
    return NULL;
}

void initialize_scheduler(TaskScheduler *scheduler) {
    scheduler->task_count = 0;
    scheduler->running = 1;
}

void add_task(TaskScheduler *scheduler, const char *name, int interval, void (*task_func)(void)) {
    if (scheduler->task_count < MAX_TASKS) {
        strcpy(scheduler->tasks[scheduler->task_count].name, name);
        scheduler->tasks[scheduler->task_count].interval = interval;
        scheduler->tasks[scheduler->task_count].task_func = task_func;
        scheduler->task_count++;
        printf("✅ Added task: '%s' with interval: %d seconds!\n", name, interval);
    } else {
        printf("⚠️ Error: Maximum task limit reached!\n");
    }
}

void start_scheduler(TaskScheduler *scheduler) {
    printf("🚀 Starting task scheduler...\n");
    pthread_create(&scheduler->thread_id, NULL, run_tasks, (void *)scheduler);
}

void stop_scheduler(TaskScheduler *scheduler) {
    printf("🔴 Stopping task scheduler...\n");
    scheduler->running = 0;
    pthread_join(scheduler->thread_id, NULL);
}

int main() {
    TaskScheduler scheduler;
    initialize_scheduler(&scheduler);
    
    add_task(&scheduler, "Task 1", 2, task1);
    add_task(&scheduler, "Task 2", 4, task2);
    add_task(&scheduler, "Task 3", 6, task3);

    start_scheduler(&scheduler);

    printf("⌛ The scheduler is now running! Press Enter to stop...\n");
    getchar(); // Wait for user input

    stop_scheduler(&scheduler);
    printf("✅ Task scheduler stopped. Goodbye!\n");

    return 0;
}