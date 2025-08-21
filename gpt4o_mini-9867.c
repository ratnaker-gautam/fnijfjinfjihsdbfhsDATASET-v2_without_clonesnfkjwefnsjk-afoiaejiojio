//GPT-4o-mini DATASET v1.0 Category: Task Scheduler ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <pthread.h>
#include <time.h>

#define MAX_TASKS 100
#define NAME_LENGTH 50

typedef struct {
    char name[NAME_LENGTH];
    int interval;  // Time in seconds
    int duration;  // Duration for task execution
    int run_count;
    pthread_t thread;
} Task;

Task task_list[MAX_TASKS];
int task_count = 0;
pthread_mutex_t task_mutex;

void* execute_task(void* arg) {
    Task* task = (Task*)arg;
    while (task->run_count > 0) {
        printf("Executing task: %s\n", task->name);
        sleep(task->duration);
        printf("Task %s completed.\n", task->name);
        task->run_count--;
        if (task->run_count > 0) {
            sleep(task->interval);
        }
    }
    return NULL;
}

void add_task(const char* name, int interval, int duration, int run_count) {
    pthread_mutex_lock(&task_mutex);
    if (task_count < MAX_TASKS) {
        Task* new_task = &task_list[task_count++];
        strncpy(new_task->name, name, NAME_LENGTH);
        new_task->interval = interval;
        new_task->duration = duration;
        new_task->run_count = run_count;
        pthread_create(&new_task->thread, NULL, execute_task, new_task);
        printf("Task added: %s (Interval: %d, Duration: %d, Runs: %d)\n", name, interval, duration, run_count);
    } else {
        printf("Error: Max task count reached.\n");
    }
    pthread_mutex_unlock(&task_mutex);
}

void remove_task(const char* name) {
    pthread_mutex_lock(&task_mutex);
    for (int i = 0; i < task_count; i++) {
        if (strcmp(task_list[i].name, name) == 0) {
            pthread_cancel(task_list[i].thread);
            printf("Task removed: %s\n", task_list[i].name);
            for (int j = i; j < task_count - 1; j++) {
                task_list[j] = task_list[j + 1];
            }
            task_count--;
            break;
        }
    }
    pthread_mutex_unlock(&task_mutex);
}

void display_tasks() {
    pthread_mutex_lock(&task_mutex);
    printf("\nCurrent Tasks:\n");
    for (int i = 0; i < task_count; i++) {
        printf("  [%d] %s (Interval: %d, Duration: %d, Remaining Runs: %d)\n",
               i, task_list[i].name, task_list[i].interval, task_list[i].duration, task_list[i].run_count);
    }
    pthread_mutex_unlock(&task_mutex);
}

void cleanup_tasks() {
    for (int i = 0; i < task_count; i++) {
        pthread_cancel(task_list[i].thread);
    }
}

int main() {
    pthread_mutex_init(&task_mutex, NULL);
    add_task("Task 1", 2, 1, 5);
    add_task("Task 2", 3, 2, 3);
    add_task("Task 3", 1, 1, 4);
    
    sleep(10); // Let the tasks run for a while
    display_tasks();
    
    remove_task("Task 2");
    display_tasks();
    
    sleep(10); // Let the remaining tasks finish
    cleanup_tasks();
    
    pthread_mutex_destroy(&task_mutex);
    return 0;
}