//GPT-4o-mini DATASET v1.0 Category: Task Scheduler ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <pthread.h>
#include <time.h>
#include <sys/types.h>
#include <sys/time.h>

#define MAX_TASKS 100
#define TASK_NAME_LENGTH 50

typedef struct {
    char name[TASK_NAME_LENGTH];
    int interval; // interval in seconds
    int next_run; // next time to run (in seconds since epoch)
} Task;

typedef struct {
    Task tasks[MAX_TASKS];
    int task_count;
    pthread_mutex_t lock;
} TaskScheduler;

void add_task(TaskScheduler *scheduler, const char *name, int interval) {
    pthread_mutex_lock(&scheduler->lock);
    
    if (scheduler->task_count >= MAX_TASKS) {
        printf("Cannot add more tasks, limit reached.\n");
    } else {
        Task new_task;
        strncpy(new_task.name, name, TASK_NAME_LENGTH);
        new_task.interval = interval;
        new_task.next_run = time(NULL) + interval;

        scheduler->tasks[scheduler->task_count] = new_task;
        scheduler->task_count++;
        printf("Task added: %s, interval: %d seconds.\n", name, interval);
    }
    
    pthread_mutex_unlock(&scheduler->lock);
}

void run_task(Task *task) {
    printf("Running task: %s\n", task->name);
}

void *task_runner(void *arg) {
    TaskScheduler *scheduler = (TaskScheduler *)arg;
    
    while (1) {
        sleep(1);
        
        pthread_mutex_lock(&scheduler->lock);
        int current_time = time(NULL);
        
        for (int i = 0; i < scheduler->task_count; i++) {
            if (current_time >= scheduler->tasks[i].next_run) {
                run_task(&scheduler->tasks[i]);
                scheduler->tasks[i].next_run = current_time + scheduler->tasks[i].interval;
            }
        }
        
        pthread_mutex_unlock(&scheduler->lock);
    }
    
    return NULL;
}

void print_tasks(const TaskScheduler *scheduler) {
    pthread_mutex_lock(&scheduler->lock);
    
    printf("Current tasks in the scheduler:\n");
    for (int i = 0; i < scheduler->task_count; i++) {
        printf("Task Name: %s, Interval: %d seconds, Next Run: %d\n",
               scheduler->tasks[i].name,
               scheduler->tasks[i].interval,
               scheduler->tasks[i].next_run);
    }
    
    pthread_mutex_unlock(&scheduler->lock);
}

int main() {
    TaskScheduler scheduler;
    scheduler.task_count = 0;
    pthread_mutex_init(&scheduler.lock, NULL);
    
    add_task(&scheduler, "Task1", 5);
    add_task(&scheduler, "Task2", 10);
    add_task(&scheduler, "Task3", 15);

    pthread_t runner_thread;
    pthread_create(&runner_thread, NULL, task_runner, &scheduler);

    // Main loop to display tasks
    while (1) {
        print_tasks(&scheduler);
        sleep(10); // Print tasks every 10 seconds
    }

    pthread_join(runner_thread, NULL);
    pthread_mutex_destroy(&scheduler.lock);

    return 0;
}