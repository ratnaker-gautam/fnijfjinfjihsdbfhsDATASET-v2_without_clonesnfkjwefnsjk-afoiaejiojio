//GPT-4o-mini DATASET v1.0 Category: Task Scheduler ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <stdbool.h>
#include <time.h>

#define MAX_TASKS 10
#define TASK_NAME_LENGTH 50
#define SLEEP_TIME 1

typedef struct {
    char name[TASK_NAME_LENGTH];
    int interval; // in seconds
    bool active;
    void (*task_function)(void);
} Task;

Task task_list[MAX_TASKS];
int task_count = 0;
pthread_mutex_t task_mutex;

void execute_task(Task *task) {
    while (task->active) {
        printf("Executing task: %s\n", task->name);
        task->task_function();
        sleep(task->interval);
    }
}

void add_task(const char* name, int interval, void (*task_function)(void)) {
    pthread_mutex_lock(&task_mutex);
    if (task_count < MAX_TASKS) {
        snprintf(task_list[task_count].name, TASK_NAME_LENGTH, "%s", name);
        task_list[task_count].interval = interval;
        task_list[task_count].active = true;
        task_list[task_count].task_function = task_function;
        printf("Added task: %s every %d seconds.\n", name, interval);
        task_count++;
    } else {
        printf("Task limit reached! Cannot add more tasks.\n");
    }
    pthread_mutex_unlock(&task_mutex);
}

void remove_task(const char* name) {
    pthread_mutex_lock(&task_mutex);
    for (int i = 0; i < task_count; i++) {
        if (strcmp(task_list[i].name, name) == 0) {
            task_list[i].active = false;
            printf("Removed task: %s\n", name);
            break;
        }
    }
    pthread_mutex_unlock(&task_mutex);
}

void cleanup_tasks() {
    for (int i = 0; i < task_count; i++) {
        task_list[i].active = false;
    }
}

void perform_task_one() {
    printf("Task One: Checking system status...\n");
}

void perform_task_two() {
    printf("Task Two: Scanning for intruders...\n");
}

void perform_task_three() {
    printf("Task Three: Verifying integrity of files...\n");
}

void* task_scheduler(void* arg) {
    while (true) {
        pthread_mutex_lock(&task_mutex);
        for (int i = 0; i < task_count; i++) {
            if (task_list[i].active) {
                execute_task(&task_list[i]);
            }
        }
        pthread_mutex_unlock(&task_mutex);
        sleep(SLEEP_TIME);
    }
    return NULL;
}

int main() {
    pthread_mutex_init(&task_mutex, NULL);
    pthread_t scheduler_thread;

    add_task("System Status Check", 5, perform_task_one);
    add_task("Intruder Scan", 10, perform_task_two);
    add_task("File Integrity Check", 15, perform_task_three);

    if (pthread_create(&scheduler_thread, NULL, task_scheduler, NULL)) {
        fprintf(stderr, "Error creating thread\n");
        return 1;
    }

    printf("Task Scheduler is running. Press Enter to exit...\n");
    getchar(); // Wait for user to press Enter

    cleanup_tasks();

    pthread_join(scheduler_thread, NULL);
    pthread_mutex_destroy(&task_mutex);
    printf("Task Scheduler terminated safely.\n");

    return 0;
}