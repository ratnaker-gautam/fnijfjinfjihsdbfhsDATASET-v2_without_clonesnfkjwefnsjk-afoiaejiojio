//GPT-4o-mini DATASET v1.0 Category: Task Scheduler ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <string.h>
#include <time.h>
#include <sys/time.h>

#define MAX_TASKS 10
#define TASK_NAME_LEN 20

typedef struct {
    char name[TASK_NAME_LEN];
    int interval; // in seconds
    int duration; // in seconds
    int run_count;
} Task;

typedef struct {
    Task tasks[MAX_TASKS];
    int task_count;
    pthread_mutex_t lock;
} TaskScheduler;

TaskScheduler scheduler;

void init_scheduler() {
    scheduler.task_count = 0;
    pthread_mutex_init(&scheduler.lock, NULL);
}

void add_task(const char* name, int interval, int duration) {
    pthread_mutex_lock(&scheduler.lock);
    if (scheduler.task_count < MAX_TASKS) {
        strncpy(scheduler.tasks[scheduler.task_count].name, name, TASK_NAME_LEN);
        scheduler.tasks[scheduler.task_count].interval = interval;
        scheduler.tasks[scheduler.task_count].duration = duration;
        scheduler.tasks[scheduler.task_count].run_count = 0;
        scheduler.task_count++;
    } else {
        printf("Task limit reached, cannot add more tasks.\n");
    }
    pthread_mutex_unlock(&scheduler.lock);
}

void* run_task(void* arg) {
    Task* task = (Task*)arg;
    while (task->run_count < task->duration) {
        printf("Task: %s is running. Run Count: %d\n", task->name, task->run_count + 1);
        task->run_count++;
        sleep(task->interval);
    }
    return NULL;
}

void start_tasks() {
    pthread_t threads[MAX_TASKS];

    pthread_mutex_lock(&scheduler.lock);
    for (int i = 0; i < scheduler.task_count; i++) {
        pthread_create(&threads[i], NULL, run_task, (void*)&scheduler.tasks[i]);
    }
    pthread_mutex_unlock(&scheduler.lock);

    for (int i = 0; i < scheduler.task_count; i++) {
        pthread_join(threads[i], NULL);
    }
}

void cleanup_scheduler() {
    pthread_mutex_destroy(&scheduler.lock);
}

int main() {
    init_scheduler();

    add_task("Task_A", 1, 5);
    add_task("Task_B", 2, 3);
    add_task("Task_C", 4, 4);
    
    printf("Starting Task Scheduler...\n");
    start_tasks();

    cleanup_scheduler();
    printf("All tasks completed.\n");
    
    return 0;
}