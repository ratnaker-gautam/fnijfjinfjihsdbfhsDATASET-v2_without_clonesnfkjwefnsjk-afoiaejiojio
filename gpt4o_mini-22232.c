//GPT-4o-mini DATASET v1.0 Category: Task Scheduler ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>
#include <stdbool.h>
#include <pthread.h>
#include <string.h>

#define MAX_TASKS 100
#define NAME_LENGTH 50
#define SLEEP_DURATION 1

typedef struct {
    char name[NAME_LENGTH];
    int interval;
    int execution_count;
    bool is_active;
} Task;

Task task_list[MAX_TASKS];
int task_count = 0;
pthread_mutex_t lock;

void* execute_task(void* arg) {
    Task* task = (Task*)arg;

    while (task->is_active) {
        sleep(task->interval);
        pthread_mutex_lock(&lock);
        
        if (task->execution_count > 0) {
            task->execution_count--;
            printf("Executing Task: %s\n", task->name);
        } else {
            printf("Task: %s has reached its execution limit and will now stop.\n", task->name);
            task->is_active = false;
        }
        
        pthread_mutex_unlock(&lock);
    }
    return NULL;
}

void add_task(char* name, int interval, int execution_count) {
    if (task_count >= MAX_TASKS) {
        printf("Maximum task limit reached! Can't add more tasks.\n");
        return;
    }
    
    pthread_mutex_lock(&lock);
    
    Task new_task;
    strncpy(new_task.name, name, NAME_LENGTH);
    new_task.interval = interval;
    new_task.execution_count = execution_count;
    new_task.is_active = true;
    
    task_list[task_count++] = new_task;
    
    pthread_t task_thread;
    pthread_create(&task_thread, NULL, execute_task, (void*)&task_list[task_count - 1]);
    pthread_detach(task_thread);
    
    pthread_mutex_unlock(&lock);
}

void list_tasks() {
    pthread_mutex_lock(&lock);
    printf("Current Tasks:\n");
    for (int i = 0; i < task_count; i++) {
        printf("Task %d: %s | Interval: %d | Remaining Executions: %d | Active: %s\n",
               i + 1,
               task_list[i].name,
               task_list[i].interval,
               task_list[i].execution_count,
               task_list[i].is_active ? "Yes" : "No");
    }
    pthread_mutex_unlock(&lock);
}

void terminate_all_tasks() {
    pthread_mutex_lock(&lock);
    for (int i = 0; i < task_count; i++) {
        task_list[i].is_active = false;
    }
    pthread_mutex_unlock(&lock);
}

void paranoid_mode() {
    printf("Entering Paranoid Mode...\n");
    for (int i = 0; i < task_count; i++) {
        printf("Ensuring task %d is still running...\n", i + 1);
        if (!task_list[i].is_active) {
            printf("Warning: Task %s has stopped unexpectedly!\n", task_list[i].name);
        }
    }
    printf("All tasks checked.\n");
}

int main() {
    pthread_mutex_init(&lock, NULL);
    
    char command[100];
    while (true) {
        printf("\nTask Scheduler > ");
        fgets(command, sizeof(command), stdin);
        
        char* token = strtok(command, " \n");
        if (token == NULL) continue;

        if (strcmp(token, "add") == 0) {
            char name[NAME_LENGTH];
            int interval, count;
            token = strtok(NULL, " \n");
            if (token) strcpy(name, token);
            else continue;

            token = strtok(NULL, " \n");
            if (token) interval = atoi(token);
            else continue;

            token = strtok(NULL, " \n");
            if (token) count = atoi(token);
            else continue;

            add_task(name, interval, count);
            printf("Task %s added with an interval of %d seconds and will execute %d times.\n", name, interval, count);
        } else if (strcmp(token, "list") == 0) {
            list_tasks();
        } else if (strcmp(token, "terminate") == 0) {
            terminate_all_tasks();
            printf("All tasks have been requested to stop.\n");
        } else if (strcmp(token, "paranoid") == 0) {
            paranoid_mode();
        } else if (strcmp(token, "exit") == 0) {
            printf("Exiting Task Scheduler...\n");
            terminate_all_tasks();
            break;
        } else {
            printf("Unknown command: %s\n", token);
        }
    }

    pthread_mutex_destroy(&lock);
    return 0;
}