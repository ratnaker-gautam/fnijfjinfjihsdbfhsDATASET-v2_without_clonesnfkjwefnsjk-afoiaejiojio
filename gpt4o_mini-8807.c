//GPT-4o-mini DATASET v1.0 Category: Task Scheduler ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <time.h>
#include <string.h>

#define MAX_TASKS 10
#define TASK_NAME_LEN 50

typedef struct {
    char name[TASK_NAME_LEN];
    int interval; // in seconds
    void (*task_function)(void);
    int active;
} Task;

Task task_list[MAX_TASKS];
int task_count = 0;
pthread_mutex_t task_mutex;

void example_task_1() {
    printf("Executing Task 1: Current time is %ld\n", time(NULL));
}

void example_task_2() {
    printf("Executing Task 2: Current time is %ld\n", time(NULL));
}

void example_task_3() {
    printf("Executing Task 3: Current time is %ld\n", time(NULL));
}

void* task_scheduler(void* arg) {
    while (1) {
        pthread_mutex_lock(&task_mutex);
        for (int i = 0; i < task_count; i++) {
            if (task_list[i].active) {
                static time_t last_run[MAX_TASKS] = {0}; // Store last run time for each task
                time_t current_time = time(NULL);
                if (difftime(current_time, last_run[i]) >= task_list[i].interval) {
                    task_list[i].task_function();
                    last_run[i] = current_time;
                }
            }
        }
        pthread_mutex_unlock(&task_mutex);
        usleep(100000); // Sleep for a short period to avoid busy waiting
    }
    return NULL;
}

void add_task(const char* name, int interval, void (*task_function)(void)) {
    pthread_mutex_lock(&task_mutex);
    if (task_count < MAX_TASKS) {
        strncpy(task_list[task_count].name, name, TASK_NAME_LEN - 1);
        task_list[task_count].name[TASK_NAME_LEN - 1] = '\0';
        task_list[task_count].interval = interval;
        task_list[task_count].task_function = task_function;
        task_list[task_count].active = 1;
        task_count++;
        printf("Added Task: %s, Interval: %d seconds\n", name, interval);
    } else {
        printf("Task list is full! Cannot add more tasks.\n");
    }
    pthread_mutex_unlock(&task_mutex);
}

void remove_task(const char* name) {
    pthread_mutex_lock(&task_mutex);
    for (int i = 0; i < task_count; i++) {
        if (strncmp(task_list[i].name, name, TASK_NAME_LEN) == 0) {
            printf("Removing Task: %s\n", task_list[i].name);
            for (int j = i; j < task_count - 1; j++) {
                task_list[j] = task_list[j + 1]; // Shift tasks left
            }
            task_count--;
            break;
        }
    }
    pthread_mutex_unlock(&task_mutex);
}

void list_tasks() {
    pthread_mutex_lock(&task_mutex);
    printf("Current Tasks:\n");
    for (int i = 0; i < task_count; i++) {
        printf(" - %s (Interval: %d seconds, Active: %d)\n", task_list[i].name, task_list[i].interval, task_list[i].active);
    }
    pthread_mutex_unlock(&task_mutex);
}

int main() {
    pthread_t scheduler_thread;
    pthread_mutex_init(&task_mutex, NULL);

    // Adding some tasks
    add_task("Task1", 2, example_task_1);
    add_task("Task2", 4, example_task_2);
    add_task("Task3", 6, example_task_3);

    pthread_create(&scheduler_thread, NULL, task_scheduler, NULL);

    // Simulate main program running for a while
    char command[100];
    while (1) {
        printf("Enter 'list' to list tasks, 'remove <task_name>' to remove a task, or 'exit' to quit:\n");
        fgets(command, sizeof(command), stdin);
        command[strcspn(command, "\n")] = 0; // remove newline character
        
        if (strncmp(command, "list", 4) == 0) {
            list_tasks();
        } else if (strncmp(command, "remove ", 7) == 0) {
            remove_task(command + 7);
        } else if (strncmp(command, "exit", 4) == 0) {
            break;
        }
    }

    pthread_mutex_destroy(&task_mutex);
    pthread_cancel(scheduler_thread);
    pthread_join(scheduler_thread, NULL);

    return 0;
}